using System.Collections.Concurrent;
using System.Net;
using ENet.Managed;
using Microsoft.Extensions.Options;
using Worms.Server.Services.Implementations;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;
using Worms.Server.Services.Networking;

namespace Worms.Server.Api.Match;

/// <summary>ENet host for match traffic: peer map, send/receive, feed MatchMessageHandler.</summary>
public sealed class MatchTransport : IMatchTransport, IHostedService, IDisposable
{
    private readonly MatchOptions _options;
    private readonly ActiveMatchService _matches;
    private readonly MatchMessageHandler _handler;
    private readonly ILogger<MatchTransport> _logger;

    private readonly ConcurrentDictionary<int, ENetPeer> _peersByUser = new();
    private readonly ConcurrentDictionary<uint, int> _userByPeerId = new();
    private readonly ConcurrentDictionary<string, HashSet<int>> _usersByMatch = new();

    private ENetHost? _host;
    private CancellationTokenSource? _cts;
    private Task? _loop;
    private int _nextPeerKey;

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
        ManagedENet.Startup();
        _host = new ENetHost(new IPEndPoint(IPAddress.Any, _options.Port), peers: 32, channels: 2);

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
        ManagedENet.Shutdown(delete: false);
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
        if (_host is null || !_peersByUser.TryGetValue(userId, out var peer) || peer.IsNull)
            return;

        var bytes = NetworkEventSerializer.Serialize(ev);
        try
        {
            peer.Send(0, bytes, ENetPacketFlags.Reliable);
        }
        catch (Exception ex)
        {
            _logger.LogWarning(ex.Message);
        }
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
                var netEvent = _host.CheckEvents();
                if (netEvent.Type == ENetEventType.None)
                {
                    netEvent = _host.Service(TimeSpan.FromMilliseconds(15));
                    if (netEvent.Type == ENetEventType.None)
                        break;
                    polled = true;
                }

                HandleEvent(netEvent);
            }
        }
    }

    /// <summary>Dispatches connect, receive, and disconnect events.</summary>
    private void HandleEvent(ENetEvent netEvent)
    {
        switch (netEvent.Type)
        {
            case ENetEventType.Connect:
                OnConnect(netEvent.Peer);
                break;
            case ENetEventType.Receive:
                OnReceive(netEvent.Peer, netEvent.Packet);
                netEvent.Packet.Destroy();
                break;
            case ENetEventType.Disconnect:
                OnDisconnect(netEvent.Peer);
                break;
        }
    }

    /// <summary>Assigns the peer to an open match slot and records peer mappings.</summary>
    private void OnConnect(ENetPeer peer)
    {
        var peerId = AssignPeerKey(peer);
        var userId = _matches.TryAssignPeerToOpenMatch(peerId, out var matchId);
        if (userId is null || matchId is null)
        {
            _logger.LogWarning("Peer {PeerId} connected but no open match slot", peerId);
            peer.DisconnectNow(0);
            return;
        }

        _peersByUser[userId.Value] = peer;
        _userByPeerId[peerId] = userId.Value;
        _usersByMatch.AddOrUpdate(
            matchId,
            _ => [userId.Value],
            (_, set) =>
            {
                lock (set) set.Add(userId.Value);
                return set;
            });

        _logger.LogInformation("Peer {PeerId} joined match {MatchId} as user {UserId}", peerId, matchId, userId);
    }

    /// <summary>Deserializes a packet and forwards it to the match handler.</summary>
    private void OnReceive(ENetPeer peer, ENetPacket packet)
    {
        var peerId = GetPeerKey(peer);
        if (!_userByPeerId.TryGetValue(peerId, out var userId))
            return;
        if (!_matches.TryGetPeerBinding(peerId, out var matchId, out _))
            return;

        var data = packet.Data;
        if (data.IsEmpty)
            return;

        var buffer = data.ToArray();
        var ev = NetworkEventSerializer.Deserialize(buffer);
        if (ev is null)
            return;

        _handler.Handle(userId, matchId, ev);
    }

    /// <summary>Clears peer bindings when a client disconnects or times out.</summary>
    private void OnDisconnect(ENetPeer peer)
    {
        var peerId = GetPeerKey(peer);
        _matches.OnPeerDisconnected(peerId);
        if (_userByPeerId.TryRemove(peerId, out var userId))
            _peersByUser.TryRemove(userId, out _);
    }

    /// <summary>Stores a monotonic key on the peer (ENet.Managed has no Peer.ID).</summary>
    private uint AssignPeerKey(ENetPeer peer)
    {
        var id = (uint)Interlocked.Increment(ref _nextPeerKey);
        peer.UserData = (IntPtr)id;
        return id;
    }

    /// <summary>Reads the key previously stored in peer UserData.</summary>
    private static uint GetPeerKey(ENetPeer peer) => (uint)peer.UserData;
}
