using Worms.Server.Api.Dtos;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Models;

namespace Worms.Server.Api.Endpoints;

/// <summary>HTTP map list and upsert routes.</summary>
public static class MapEndpoints
{
    /// <summary>Maps GET/POST /api/maps.</summary>
    public static void MapMapEndpoints(this WebApplication app)
    {
        app.MapGet("/api/maps", async (IMapRepository maps) =>
        {
            var list = await maps.GetAllAsync();
            return Results.Ok(new { maps = list.Select(ToDto).ToList() });
        }).WithTags("Maps");

        app.MapGet("/api/map", async (string mapId, IMapRepository maps) =>
        {
            var map = await maps.GetByIdAsync(mapId);
            return Results.Ok(new { map });
        }).WithTags("Maps");

        app.MapPost("/api/maps", async (MapDto body, IMapRepository maps) =>
        {
            if (string.IsNullOrWhiteSpace(body.Id))
                return Results.BadRequest(new { error = "id is required" });

            if (body.ControlPoints is null || body.ControlPoints.Count < 2)
                return Results.BadRequest(new { error = "at least 2 control points are required" });

            for (var i = 1; i < body.ControlPoints.Count; i++)
            {
                if (body.ControlPoints[i].X <= body.ControlPoints[i - 1].X)
                    return Results.BadRequest(new { error = "Spline X coordinates must increase" });
            }

            var info = new MapInfo
            {
                Id = body.Id.Trim(),
                Width = body.Width,
                Height = body.Height,
                ControlPoints = body.ControlPoints
                    .Select(p => new ControlPoint { X = p.X, Y = p.Y })
                    .ToList()
            };

            var (saved, created) = await maps.UpsertAsync(info);
            var dto = ToDto(saved);
            return created ? Results.Created($"/api/maps/{saved.Id}", dto) : Results.Ok(dto);
        }).WithTags("Maps");
    }

    private static MapDto ToDto(MapInfo m) =>
        new(
            m.Id,
            m.Width,
            m.Height,
            m.ControlPoints.Select(p => new ControlPointDto(p.X, p.Y)).ToList());
}
