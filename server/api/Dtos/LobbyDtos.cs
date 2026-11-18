namespace Worms.Server.Api.Dtos;

public record CreateChallengeRequest(
    int FromUserId,
    int ToUserId,
    string MapId,
    int TurnSeconds,
    int WeaponCount);

public record ChallengeActionRequest(int UserId);

public record ChallengeDto(
    Guid ChallengeId,
    int FromUserId,
    string MapId,
    int TurnSeconds,
    int WeaponCount,
    string Status);

public record MatchJoinDto(string MatchId, string Host, int Port);

public record ChallengeResultDto(
    string Status,
    Guid ChallengeId,
    MatchJoinDto? Match);
