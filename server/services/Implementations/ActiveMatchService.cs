using System.Collections.Concurrent;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Implementations;

/// <summary>In-memory match state: peer slots, Init/Ready/turn flow, relay, EndGame.</summary>
public sealed class ActiveMatchService(
    IServiceProvider services,
    IServiceScopeFactory scopeFactory,
    InitialMatchStateBuilder stateBuilder) : IActiveMatchService
{
    private readonly ConcurrentDictionary<string, ActiveMatch> _matches = new();
    private readonly ConcurrentDictionary<object, (string MatchId, int UserId)> _peerUsers = new();

    private IMatchTransport Transport => services.GetRequiredService<IMatchTransport>();

    /// <summary>Registers a new match after lobby accept.</summary>
    public ActiveMatch Create(
        string matchId,
        int playerAUserId,
        int playerBUserId,
        string mapId,
        int weaponCount)
    {
        var match = new ActiveMatch
        {
            MatchId = matchId,
            PlayerAUserId = playerAUserId,
            PlayerBUserId = playerBUserId,
            MapId = mapId,
            WeaponCount = weaponCount
        };
        _matches[matchId] = match;
        return match;
    }

    /// <summary>Returns a match by id, or null if missing.</summary>
    public ActiveMatch? Get(string matchId) =>
        _matches.TryGetValue(matchId, out var m) ? m : null;

    /// <summary>Fills the next free player slot on the given match.</summary>
    public int? TryAssignPeer(string matchId, object peerKey)
    {
        if (!_matches.TryGetValue(matchId, out var match))
            return null;

        if (!match.PlayerAConnected)
        {
            match.PlayerAConnected = true;
            _peerUsers[peerKey] = (matchId, match.PlayerAUserId);
            if (match.PlayerAConnected && match.PlayerBConnected)
                match.Phase = ActiveMatchPhase.CharacterSelect;
            return match.PlayerAUserId;
        }

        if (!match.PlayerBConnected)
        {
            match.PlayerBConnected = true;
            _peerUsers[peerKey] = (matchId, match.PlayerBUserId);
            if (match.PlayerAConnected && match.PlayerBConnected)
                match.Phase = ActiveMatchPhase.CharacterSelect;
            return match.PlayerBUserId;
        }

        return null;
    }

    /// <summary>Assigns the peer to the newest match that still needs a slot.</summary>
    public int? TryAssignPeerToOpenMatch(object peerKey, out string? matchId)
    {
        matchId = null;
        var open = _matches.Values
            .Where(m => m.Phase is ActiveMatchPhase.WaitingForPeers or ActiveMatchPhase.CharacterSelect)
            .Where(m => !m.PlayerAConnected || !m.PlayerBConnected)
            .OrderByDescending(m => m.MatchId)
            .FirstOrDefault();

        if (open is null)
            return null;

        matchId = open.MatchId;
        return TryAssignPeer(open.MatchId, peerKey);
    }

    /// <summary>Marks the peer's player slot as disconnected.</summary>
    public void OnPeerDisconnected(object peerKey)
    {
        if (_peerUsers.TryRemove(peerKey, out var info) &&
            _matches.TryGetValue(info.MatchId, out var match))
        {
            if (info.UserId == match.PlayerAUserId)
                match.PlayerAConnected = false;
            else if (info.UserId == match.PlayerBUserId)
                match.PlayerBConnected = false;

            if(match.Phase != ActiveMatchPhase.Finished) {
                var target = match.PlayerAConnected ? match.PlayerAUserId : match.PlayerBUserId;
                Transport.SendTo(target, new EndGameEvent(Win: true));
            }
        }
    }

    /// <summary>Looks up matchId and userId for a connected peer.</summary>
    public bool TryGetPeerBinding(object peerKey, out string matchId, out int userId)
    {
        if (_peerUsers.TryGetValue(peerKey, out var info))
        {
            matchId = info.MatchId;
            userId = info.UserId;
            return true;
        }

        matchId = "";
        userId = 0;
        return false;
    }

    /// <summary>Routes an inbound NetworkEvent to the matching match logic.</summary>
    public void HandleMessage(int userId, string matchId, NetworkEvent ev)
    {
        if (!_matches.TryGetValue(matchId, out var match))
            return;

        switch (ev)
        {
            case CharacterSelectedEvent sel:
                OnCharacterSelected(match, userId, sel);
                break;
            case ReadyEvent:
                OnReady(match, userId);
                break;
            case EndRoundEvent:
                OnEndRound(match, userId);
                break;
            case PlayerEntitySnapshotEvent snap:
                OnSnapshot(match, userId, snap);
                break;
            case SpawnProjectileEvent
                or SpawnHitFieldEvent
                or DestroyEntityEvent
                or SpawnWeaponEvent
                or WeaponPickupEvent:
                RelayIfActive(match, userId, ev);
                break;
        }
    }

    /// <summary>Stores character picks; when both are in, sends Init and weapons.</summary>
    private void OnCharacterSelected(ActiveMatch match, int userId, CharacterSelectedEvent sel)
    {
        if (userId == match.PlayerAUserId)
            match.PlayerASelection = sel;
        else if (userId == match.PlayerBUserId)
            match.PlayerBSelection = sel;
        else
            return;

        if (match.PlayerASelection is null || match.PlayerBSelection is null)
            return;

        var map = ResolveMap(match.MapId);
        if (map is null)
            return;

        var built = stateBuilder.Build(match, map);

        match.PlayerAEntityId = built.PlayerAEntityId;
        match.PlayerBEntityId = built.PlayerBEntityId;
        match.PlayerAHealth = match.PlayerASelection.Health;
        match.PlayerBHealth = match.PlayerBSelection.Health;
        match.Phase = ActiveMatchPhase.CharacterSelect;

        Transport.SendTo(match.PlayerAUserId, built.ForPlayerA);
        Transport.SendTo(match.PlayerBUserId, built.ForPlayerB);
        foreach (var weapon in built.Weapons)
            Transport.SendToMatch(match.MatchId, weapon);
    }

    /// <summary>Tracks Ready; when both are ready, starts player A's round.</summary>
    private void OnReady(ActiveMatch match, int userId)
    {
        if (userId == match.PlayerAUserId)
            match.PlayerAReady = true;
        else if (userId == match.PlayerBUserId)
            match.PlayerBReady = true;
        else
            return;

        if (!match.PlayerAReady || !match.PlayerBReady)
            return;
        if (match.PlayerAEntityId is null)
            return;

        match.Phase = ActiveMatchPhase.InProgress;
        match.ActivePlayerEntityId = match.PlayerAEntityId;
        Transport.SendToMatch(match.MatchId, new StartRoundEvent(match.PlayerAEntityId.Value));
    }

    /// <summary>Ends the active player's turn and starts the opponent's.</summary>
    private void OnEndRound(ActiveMatch match, int userId)
    {
        if (match.Phase != ActiveMatchPhase.InProgress)
            return;
        if (match.ActivePlayerEntityId is null || match.PlayerAEntityId is null || match.PlayerBEntityId is null)
            return;

        var isA = userId == match.PlayerAUserId;
        var activeIsA = match.ActivePlayerEntityId == match.PlayerAEntityId;
        if (isA != activeIsA)
            return;

        var next = activeIsA ? match.PlayerBEntityId.Value : match.PlayerAEntityId.Value;
        match.ActivePlayerEntityId = next;
        Transport.SendToMatch(match.MatchId, new StartRoundEvent(next));
    }

    /// <summary>Relays snapshots, tracks HP, and ends the match at health &lt;= 0.</summary>
    private void OnSnapshot(ActiveMatch match, int userId, PlayerEntitySnapshotEvent snap)
    {
        //RelayIfActive(match, userId, snap);
        RelayAllways(match, userId, snap);

        if (match.PlayerAEntityId == snap.EntityId)
            match.PlayerAHealth = snap.Health;
        else if (match.PlayerBEntityId == snap.EntityId)
            match.PlayerBHealth = snap.Health;

        if (snap.Health > 0f || match.Phase == ActiveMatchPhase.Finished)
            return;

        match.Phase = ActiveMatchPhase.Finished;
        var deadIsA = match.PlayerAEntityId == snap.EntityId;
        Transport.SendTo(match.PlayerAUserId, new EndGameEvent(Win: !deadIsA));
        Transport.SendTo(match.PlayerBUserId, new EndGameEvent(Win: deadIsA));
    }

    /// <summary>Loads map metadata from the DB (scoped repo) for Init/weapons.</summary>
    private MapInfo? ResolveMap(string mapId)
    {
        using var scope = scopeFactory.CreateScope();
        var maps = scope.ServiceProvider.GetRequiredService<IMapRepository>();
        return maps.GetByIdAsync(mapId).GetAwaiter().GetResult()
               ?? maps.GetByIdAsync("default").GetAwaiter().GetResult();
    }

    /// <summary>Forwards gameplay events from the active player to the opponent.</summary>
    private void RelayIfActive(ActiveMatch match, int userId, NetworkEvent ev)
    {
        if (match.Phase != ActiveMatchPhase.InProgress)
            return;
        if (match.ActivePlayerEntityId is null)
            return;

        var isA = userId == match.PlayerAUserId;
        var activeIsA = match.ActivePlayerEntityId == match.PlayerAEntityId;
        if (isA != activeIsA)
            return;

        var other = isA ? match.PlayerBUserId : match.PlayerAUserId;
        Transport.SendTo(other, ev);
    }

    /// <summary>
    /// Sends events to other player, regardless of activiti -> needed for snapshots
    /// </summary>
    /// <param name="match"></param>
    /// <param name="userId"></param>
    /// <param name="ev"></param>
    private void RelayAllways(ActiveMatch match, int userId, NetworkEvent ev)
    {
        if (match.Phase != ActiveMatchPhase.InProgress)
            return;
        var isA = userId == match.PlayerAUserId;
        var other = isA ? match.PlayerBUserId : match.PlayerAUserId;
        Transport.SendTo(other, ev);
    }
}
