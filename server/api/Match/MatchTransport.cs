using System.Collections.Concurrent;
using ENet;
using Microsoft.Extensions.Options;
using Worms.Server.Services.Implementations;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;
using Worms.Server.Services.Networking;
using Event = ENet.Event;

namespace Worms.Server.Api.Match;

/// <summary>ENet host for match traffic: peer map, send/receive, feed MatchMessageHandler.</summary>
public sealed class MatchTransport : IMatchTransport, IHostedService, IDisposable
{
    private readonly MatchOptions _options;
    private readonly ActiveMatchService _matches;
    private readonly MatchMessageHandler _handler;
    private readonly ILogger<MatchTransport> _logger;

    private readonly ConcurrentDictionary<int, Peer> _peersByUser = new();
    private readonly ConcurrentDictionary<uint, int> _userByPeerId = new();
    private readonly ConcurrentDictionary<string, HashSet<int>> _usersByMatch = new();

    private ENet.Host? _host;
    private CancellationTokenSource? _cts;
    private Task? _loop;

    /// <summary>Creates the transport with match options and match pipeline dependencies.</summary>
    public MatchTransport(
        IOptions<MatchOptions> options,
        ActiveMatchService matches,
        MatchMessageHandler handler,
        ILogger<MatchTransport> logger)
    {
        _options = options.Value;
        _matches = matches;
        _handler = handler;
        _logger = logger;
    }

    /// <summary>Starts the ENet host on MATCH_PORT and runs the poll loop.</summary>
    public Task StartAsync(CancellationToken cancellationToken)
    {
        Library.Initialize();
        _host = new ENet.Host();
        var address = new Address { Port = (ushort)_options.Port };
        _host.Create(address, 32, 2);

        _cts = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken);
        _loop = Task.Run(() => RunLoop(_cts.Token), _cts.Token);
        _logger.LogInformation("MatchTransport listening on UDP port {Port}", _options.Port);
        return Task.CompletedTask;
    }

    /// <summary>Stops the poll loop and tears down the ENet host.</summary>
    public async Task StopAsync(CancellationToken cancellationToken)
    {
        if (_cts is not null)
            await _cts.CancelAsync();
        if (_loop is not null)
        {
            try { await _loop; }
            catch (OperationCanceledException) { }
        }

        _host?.Dispose();
        _host = null;
        Library.Deinitialize();
    }

    /// <summary>Cancels the loop and disposes the host.</summary>
    public void Dispose()
    {
        _cts?.Cancel();
        _host?.Dispose();
    }

    /// <summary>Serializes and sends an event to one connected user.</summary>
    public void SendTo(int userId, NetworkEvent ev)
    {
        if (_host is null || !_peersByUser.TryGetValue(userId, out var peer))
            return;

        var bytes = NetworkEventSerializer.Serialize(ev);
        var packet = default(Packet);
        packet.Create(bytes, PacketFlags.Reliable);
        peer.Send(0, ref packet);
    }

    /// <summary>Sends the same event to every user in a match.</summary>
    public void SendToMatch(string matchId, NetworkEvent ev)
    {
        if (!_usersByMatch.TryGetValue(matchId, out var users))
            return;
        foreach (var userId in users.ToArray())
            SendTo(userId, ev);
    }

    /// <summary>Polls ENet events until cancellation.</summary>
    private void RunLoop(CancellationToken ct)
    {
        while (!ct.IsCancellationRequested && _host is not null)
        {
            var polled = false;
            while (!polled)
            {
                if (_host.CheckEvents(out var netEvent) <= 0)
                {
                    if (_host.Service(15, out netEvent) <= 0)
                        break;
                    polled = true;
                }

                HandleEvent(netEvent);
            }
        }
    }

    /// <summary>Dispatches connect, receive, and disconnect events.</summary>
    private void HandleEvent(Event netEvent)
    {
        switch (netEvent.Type)
        {
            case EventType.Connect:
                OnConnect(netEvent.Peer);
                break;
            case EventType.Receive:
                OnReceive(netEvent.Peer, netEvent.Packet);
                netEvent.Packet.Dispose();
                break;
            case EventType.Disconnect:
            case EventType.Timeout:
                OnDisconnect(netEvent.Peer);
                break;
        }
    }

    /// <summary>Assigns the peer to an open match slot and records peer mappings.</summary>
    private void OnConnect(Peer peer)
    {
        var userId = _matches.TryAssignPeerToOpenMatch(peer.ID, out var matchId);
        if (userId is null || matchId is null)
        {
            _logger.LogWarning("Peer {PeerId} connected but no open match slot", peer.ID);
            peer.DisconnectNow(0);
            return;
        }

        _peersByUser[userId.Value] = peer;
        _userByPeerId[peer.ID] = userId.Value;
        _usersByMatch.AddOrUpdate(
            matchId,
            _ => [userId.Value],
            (_, set) =>
            {
                lock (set) set.Add(userId.Value);
                return set;
            });

        _logger.LogInformation("Peer {PeerId} joined match {MatchId} as user {UserId}", peer.ID, matchId, userId);
    }

    /// <summary>Deserializes a packet and forwards it to the match handler.</summary>
    private void OnReceive(Peer peer, Packet packet)
    {
        if (!_userByPeerId.TryGetValue(peer.ID, out var userId))
            return;
        if (!_matches.TryGetPeerBinding(peer.ID, out var matchId, out _))
            return;

        var length = packet.Length;
        if (length <= 0)
            return;

        var buffer = new byte[length];
        packet.CopyTo(buffer);

        var ev = NetworkEventSerializer.Deserialize(buffer);
        if (ev is null)
            return;

        _handler.Handle(userId, matchId, ev);
    }

    /// <summary>Clears peer bindings when a client disconnects or times out.</summary>
    private void OnDisconnect(Peer peer)
    {
        _matches.OnPeerDisconnected(peer.ID);
        if (_userByPeerId.TryRemove(peer.ID, out var userId))
            _peersByUser.TryRemove(userId, out _);
    }
}
