namespace Worms.Server.Services.Models;

/// <summary>Lifecycle status of a lobby challenge.</summary>
public enum ChallengeStatus
{
    Pending,
    Accepted,
    Rejected,
    Expired
}
