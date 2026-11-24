namespace Worms.Server.Services.Models;

/// <summary>Result returned to the challenge creator after accept/reject/expire.</summary>
public class ChallengeResult
{
    public ChallengeStatus Status { get; set; }
    public Guid ChallengeId { get; set; }
    public MatchJoinInfo? Match { get; set; }
}
