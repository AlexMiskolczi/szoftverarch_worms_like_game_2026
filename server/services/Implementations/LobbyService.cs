using System.Collections.Concurrent;
using Microsoft.Extensions.Options;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;

namespace Worms.Server.Services.Implementations;

public class LobbyService(IOptions<MatchOptions> matchOptions) : ILobbyService
{
    private static readonly MapInfo[] Maps =
    [
        new MapInfo
        {
            Id = "default",
            Width = 20f,
            Height = 20f,
            ControlPoints =
            [
                new ControlPoint { X = 0f, Y = 1f },
                new ControlPoint { X = -4f, Y = 1f },
                new ControlPoint { X = 4f, Y = 1f }
            ]
        }
    ];

    private readonly ConcurrentDictionary<Guid, Challenge> _challenges = new();
    private readonly MatchOptions _match = matchOptions.Value;

    public IReadOnlyList<MapInfo> GetMaps() => Maps;

    public async Task<ChallengeResult> CreateAndWaitAsync(
        int fromUserId,
        int toUserId,
        string mapId,
        int turnSeconds,
        int weaponCount,
        CancellationToken cancellationToken = default)
    {
        var challenge = new Challenge
        {
            FromUserId = fromUserId,
            ToUserId = toUserId,
            MapId = mapId,
            TurnSeconds = turnSeconds,
            WeaponCount = weaponCount
        };

        _challenges[challenge.ChallengeId] = challenge;

        using var timeoutCts = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken);
        timeoutCts.CancelAfter(TimeSpan.FromSeconds(60));

        try
        {
            return await challenge.Completion.Task.WaitAsync(timeoutCts.Token);
        }
        catch (OperationCanceledException) when (!cancellationToken.IsCancellationRequested)
        {
            if (challenge.Status == ChallengeStatus.Pending)
            {
                challenge.Status = ChallengeStatus.Expired;
                var expired = new ChallengeResult
                {
                    Status = ChallengeStatus.Expired,
                    ChallengeId = challenge.ChallengeId
                };
                challenge.Completion.TrySetResult(expired);
                return expired;
            }

            return await challenge.Completion.Task;
        }
    }

    public IReadOnlyList<Challenge> GetPendingChallenges(int userId) =>
        _challenges.Values
            .Where(c => c.ToUserId == userId && c.Status == ChallengeStatus.Pending)
            .ToList();

    public ChallengeResult? Accept(Guid challengeId, int _, IActiveMatchService matches)
    {
        if (!_challenges.TryGetValue(challengeId, out var challenge))
            return null;

        if (challenge.Status != ChallengeStatus.Pending)
            return null;

        var matchId = Guid.NewGuid().ToString();
        var match = new MatchJoinInfo
        {
            MatchId = matchId,
            Host = _match.Host,
            Port = _match.Port
        };

        matches.Create(
            matchId,
            challenge.FromUserId,
            challenge.ToUserId,
            challenge.MapId,
            challenge.WeaponCount);

        challenge.Status = ChallengeStatus.Accepted;
        challenge.Match = match;

        var result = new ChallengeResult
        {
            Status = ChallengeStatus.Accepted,
            ChallengeId = challenge.ChallengeId,
            Match = match
        };

        challenge.Completion.TrySetResult(result);
        return result;
    }

    public ChallengeResult? Reject(Guid challengeId, int _)
    {
        if (!_challenges.TryGetValue(challengeId, out var challenge))
            return null;

        if (challenge.Status != ChallengeStatus.Pending)
            return null;

        challenge.Status = ChallengeStatus.Rejected;

        var result = new ChallengeResult
        {
            Status = ChallengeStatus.Rejected,
            ChallengeId = challenge.ChallengeId
        };

        challenge.Completion.TrySetResult(result);
        return result;
    }
}
