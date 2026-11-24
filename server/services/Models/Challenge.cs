namespace Worms.Server.Services.Models;

/// <summary>In-memory lobby challenge; Completion completes the create long-poll.</summary>
public class Challenge
{
    public Guid ChallengeId { get; init; } = Guid.NewGuid();
    public int FromUserId { get; init; }
    public int ToUserId { get; init; }
    public string MapId { get; init; } = null!;
    public int TurnSeconds { get; init; }
    public int WeaponCount { get; init; }
    public ChallengeStatus Status { get; set; } = ChallengeStatus.Pending;
    public MatchJoinInfo? Match { get; set; }
    public TaskCompletionSource<ChallengeResult> Completion { get; } =
        new(TaskCreationOptions.RunContinuationsAsynchronously);
}
