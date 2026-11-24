namespace Worms.Server.Api.Dtos;

/// <summary>Body to open a challenge and long-poll for the result.</summary>
public record CreateChallengeRequest(
    int FromUserId,
    int ToUserId,
    string MapId,
    int TurnSeconds,
    int WeaponCount);

/// <summary>Body for accept/reject; identifies the acting user.</summary>
public record ChallengeActionRequest(int UserId);

/// <summary>Pending challenge summary for the lobby list.</summary>
public record ChallengeDto(
    Guid ChallengeId,
    int FromUserId,
    string MapId,
    int TurnSeconds,
    int WeaponCount,
    string Status);

/// <summary>ENet match endpoint returned after accept.</summary>
public record MatchJoinDto(string MatchId, string Host, int Port);

/// <summary>Outcome of create/accept/reject (may include match join info).</summary>
public record ChallengeResultDto(
    string Status,
    Guid ChallengeId,
    MatchJoinDto? Match);
