using System.Text.Json;
using Microsoft.EntityFrameworkCore;
using Worms.Server.Data.Context;
using Worms.Server.Data.Entities;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Models;

namespace Worms.Server.Data.Repositories.Implementations;

public class MapRepository(WormsDbContext db) : IMapRepository
{
    private static readonly JsonSerializerOptions JsonOptions = new()
    {
        PropertyNamingPolicy = JsonNamingPolicy.CamelCase,
        PropertyNameCaseInsensitive = true
    };

    public async Task<IReadOnlyList<MapInfo>> GetAllAsync()
    {
        var rows = await db.Maps.AsNoTracking().ToListAsync();
        return rows.Select(ToInfo).ToList();
    }

    public async Task<MapInfo?> GetByIdAsync(string id)
    {
        var row = await db.Maps.AsNoTracking().FirstOrDefaultAsync(m => m.Id == id);
        return row is null ? null : ToInfo(row);
    }

    public async Task<(MapInfo Map, bool Created)> UpsertAsync(MapInfo map)
    {
        var existing = await db.Maps.FirstOrDefaultAsync(m => m.Id == map.Id);
        var json = JsonSerializer.Serialize(
            map.ControlPoints.Select(p => new { x = p.X, y = p.Y }),
            JsonOptions);

        if (existing is null)
        {
            db.Maps.Add(new Map
            {
                Id = map.Id,
                Width = map.Width,
                Height = map.Height,
                ControlPointsJson = json
            });
            await db.SaveChangesAsync();
            return (map, Created: true);
        }

        existing.Width = map.Width;
        existing.Height = map.Height;
        existing.ControlPointsJson = json;
        await db.SaveChangesAsync();
        return (map, Created: false);
    }

    private static MapInfo ToInfo(Map row)
    {
        var points = JsonSerializer.Deserialize<List<ControlPointDtoJson>>(row.ControlPointsJson, JsonOptions)
                     ?? [];

        return new MapInfo
        {
            Id = row.Id,
            Width = row.Width,
            Height = row.Height,
            ControlPoints = points
                .Select(p => new ControlPoint { X = p.X, Y = p.Y })
                .ToList()
        };
    }

    private sealed class ControlPointDtoJson
    {
        public float X { get; set; }
        public float Y { get; set; }
    }
}
