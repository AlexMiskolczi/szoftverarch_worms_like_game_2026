using Worms.Server.Services.Models;

namespace Worms.Server.Services.Interfaces;

/// <summary>In-memory lobby: challenge create (long-poll), list, accept, reject.</summary>
public interface ILobbyService
{
    /// <summary>Creates a challenge and waits until accept, reject, expire, or cancel.</summary>
    Task<ChallengeResult> CreateAndWaitAsync(
        int fromUserId,
        int toUserId,
        string mapId,
        int turnSeconds,
        int weaponCount,
        CancellationToken cancellationToken = default);

    /// <summary>Pending challenges addressed to the given user.</summary>
    IReadOnlyList<Challenge> GetPendingChallenges(int userId);

    /// <summary>Accepts a pending challenge and registers an active match; null if not found.</summary>
    ChallengeResult? Accept(Guid challengeId, int userId, IActiveMatchService matches);

    /// <summary>Rejects a pending challenge; null if not found.</summary>
    ChallengeResult? Reject(Guid challengeId, int userId);
}
