using Worms.Server.Services.Models;

namespace Worms.Server.Services.Interfaces;

public interface ILobbyService
{
    IReadOnlyList<string> GetMapIds();

    Task<ChallengeResult> CreateAndWaitAsync(
        int fromUserId,
        int toUserId,
        string mapId,
        int turnSeconds,
        int weaponCount,
        CancellationToken cancellationToken = default);

    IReadOnlyList<Challenge> GetPendingChallenges(int userId);

    ChallengeResult? Accept(Guid challengeId, int userId);

    ChallengeResult? Reject(Guid challengeId, int userId);
}
