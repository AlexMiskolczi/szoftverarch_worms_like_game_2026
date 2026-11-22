using Worms.Server.Services.Models;

namespace Worms.Server.Services.Interfaces;

public interface ILobbyService
{
    IReadOnlyList<MapInfo> GetMaps();

    Task<ChallengeResult> CreateAndWaitAsync(
        int fromUserId,
        int toUserId,
        string mapId,
        int turnSeconds,
        int weaponCount,
        CancellationToken cancellationToken = default);

    IReadOnlyList<Challenge> GetPendingChallenges(int userId);

    ChallengeResult? Accept(Guid challengeId, int userId, IActiveMatchService matches);

    ChallengeResult? Reject(Guid challengeId, int userId);
}
