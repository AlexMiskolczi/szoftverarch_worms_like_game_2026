namespace Worms.Server.Services.Models;

public class ChallengeResult
{
    public ChallengeStatus Status { get; set; }
    public Guid ChallengeId { get; set; }
    public MatchJoinInfo? Match { get; set; }
}
