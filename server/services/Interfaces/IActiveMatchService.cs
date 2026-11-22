using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Interfaces;

public interface IActiveMatchService
{
    ActiveMatch Create(
        string matchId,
        int playerAUserId,
        int playerBUserId,
        string mapId,
        int weaponCount);

    ActiveMatch? Get(string matchId);

    /// <summary>Assign connecting peer to next open slot. Returns userId if assigned.</summary>
    int? TryAssignPeer(string matchId, object peerKey);

    int? TryAssignPeerToOpenMatch(object peerKey, out string? matchId);

    bool TryGetPeerBinding(object peerKey, out string matchId, out int userId);

    void OnPeerDisconnected(object peerKey);

    void HandleMessage(int userId, string matchId, NetworkEvent ev);
}
