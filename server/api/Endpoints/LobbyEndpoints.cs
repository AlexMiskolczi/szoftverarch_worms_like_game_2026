using Worms.Server.Api.Dtos;
using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models;

namespace Worms.Server.Api.Endpoints;

public static class LobbyEndpoints
{
    public static void MapLobbyEndpoints(this WebApplication app)
    {
        app.MapGet("/api/maps", (ILobbyService lobby) =>
            Results.Ok(new
            {
                maps = lobby.GetMaps().Select(m => new MapDto(
                    m.Id,
                    m.Width,
                    m.Height,
                    m.ControlPoints.Select(p => new ControlPointDto(p.X, p.Y)).ToList()))
            }));

        var group = app.MapGroup("/api/lobby").WithTags("Lobby");

        group.MapPost("/challenges", async (
            CreateChallengeRequest req,
            ILobbyService lobby,
            CancellationToken cancellationToken) =>
        {
            var result = await lobby.CreateAndWaitAsync(
                req.FromUserId,
                req.ToUserId,
                req.MapId,
                req.TurnSeconds,
                req.WeaponCount,
                cancellationToken);

            return Results.Ok(ToDto(result));
        });

        group.MapGet("/challenges", (int userId, ILobbyService lobby) =>
        {
            var challenges = lobby.GetPendingChallenges(userId)
                .Select(c => new ChallengeDto(
                    c.ChallengeId,
                    c.FromUserId,
                    c.MapId,
                    c.TurnSeconds,
                    c.WeaponCount,
                    c.Status.ToString()))
                .ToList();

            return Results.Ok(new { challenges });
        });

        group.MapPost("/challenges/{challengeId:guid}/reject", (
            Guid challengeId,
            ChallengeActionRequest req,
            ILobbyService lobby) =>
        {
            var result = lobby.Reject(challengeId, req.UserId);
            return result is null ? Results.NotFound() : Results.Ok(ToDto(result));
        });

        group.MapPost("/challenges/{challengeId:guid}/accept", (
            Guid challengeId,
            ChallengeActionRequest req,
            ILobbyService lobby,
            IActiveMatchService matches) =>
        {
            var result = lobby.Accept(challengeId, req.UserId, matches);
            return result is null ? Results.NotFound() : Results.Ok(ToDto(result));
        });
    }

    private static ChallengeResultDto ToDto(ChallengeResult result) =>
        new(
            result.Status.ToString(),
            result.ChallengeId,
            result.Match is null
                ? null
                : new MatchJoinDto(result.Match.MatchId, result.Match.Host, result.Match.Port));
}
