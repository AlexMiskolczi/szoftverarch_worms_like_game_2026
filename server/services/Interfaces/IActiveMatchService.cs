using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Interfaces;

/// <summary>In-memory match lifecycle: peers, Init/Ready/turns, relay, EndGame.</summary>
public interface IActiveMatchService
{
    /// <summary>Registers a new match after lobby accept.</summary>
    ActiveMatch Create(
        string matchId,
        int playerAUserId,
        int playerBUserId,
        string mapId,
        int weaponCount);

    /// <summary>Returns a match by id, or null.</summary>
    ActiveMatch? Get(string matchId);

    /// <summary>Assigns a connecting peer to a free slot on the given match; returns userId if assigned.</summary>
    int? TryAssignPeer(string matchId, object peerKey);

    /// <summary>Assigns the peer to the newest match that still needs a slot.</summary>
    int? TryAssignPeerToOpenMatch(object peerKey, out string? matchId);

    /// <summary>Looks up matchId and userId for a connected peer.</summary>
    bool TryGetPeerBinding(object peerKey, out string matchId, out int userId);

    /// <summary>Clears peer binding when a client disconnects.</summary>
    void OnPeerDisconnected(object peerKey);

    /// <summary>Routes an inbound NetworkEvent into match logic.</summary>
    void HandleMessage(int userId, string matchId, NetworkEvent ev);
}
