using Worms.Server.Services.Models;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Implementations;

/// <summary>Builds per-player Init events and weapon spawns after character select.</summary>
public sealed class InitialMatchStateBuilder
{
    /// <summary>Init packets for A/B, weapon list, and allocated entity ids.</summary>
    public sealed record BuiltState(
        InitEvent ForPlayerA,
        InitEvent ForPlayerB,
        IReadOnlyList<SpawnWeaponEvent> Weapons,
        ulong PlayerAEntityId,
        ulong PlayerBEntityId);

    /// <summary>Requires both character selections; places players and weapons in client world space.</summary>
    public BuiltState Build(ActiveMatch match, MapInfo map)
    {
        var aSel = match.PlayerASelection
            ?? throw new InvalidOperationException("Player A selection missing");
        var bSel = match.PlayerBSelection
            ?? throw new InvalidOperationException("Player B selection missing");

        var aId = match.EntityIds.Next();
        var bId = match.EntityIds.Next();

        var worldCps = map.ControlPoints
            .Select(p => ToWorld(p, map.Width, map.Height))
            .ToList();

        var aPos = SpawnAboveTerrain(worldCps, -map.Width * 0.25f);
        var bPos = SpawnAboveTerrain(worldCps, map.Width * 0.25f);

        var forA = new InitEvent(
            aId, aSel.CharacterIndex, aPos,
            bId, bSel.CharacterIndex, bPos);

        var forB = new InitEvent(
            bId, bSel.CharacterIndex, bPos,
            aId, aSel.CharacterIndex, aPos);

        var weapons = new List<SpawnWeaponEvent>();
        var count = Math.Max(0, match.WeaponCount);
        for (var i = 0; i < count; i++)
        {
            var pos = SampleControlPath(worldCps, map.Width, i, count);
            // Lift above terrain surface (same idea as player spawn) so sprites are not buried.
            pos = new Vec2(pos.X, pos.Y + 1f);
            var weaponId = (uint)(i % 2) + 1;
            weapons.Add(new SpawnWeaponEvent(pos, weaponId, match.EntityIds.Next()));
        }

        return new BuiltState(forA, forB, weapons, aId, bId);
    }

    /// <summary>Editor space [0,W]x[0,H] to client-centered world (-W/2, -H/2).</summary>
    private static Vec2 ToWorld(ControlPoint p, float width, float height) =>
        new(p.X - width * 0.5f, p.Y - height * 0.5f);

    /// <summary>Player spawn at world X, Y = terrain height on CP polyline + 1.</summary>
    private static Vec2 SpawnAboveTerrain(IReadOnlyList<Vec2> worldCps, float worldX)
    {
        if (worldCps.Count == 0)
            return new Vec2(worldX, 1f);

        var terrainY = SampleHeightAtX(worldCps, worldX);
        return new Vec2(worldX, terrainY + 1f);
    }

    /// <summary>Linear height sample on a strictly increasing-X polyline.</summary>
    private static float SampleHeightAtX(IReadOnlyList<Vec2> cps, float x)
    {
        if (cps.Count == 1)
            return cps[0].Y;

        if (x <= cps[0].X)
            return cps[0].Y;
        if (x >= cps[^1].X)
            return cps[^1].Y;

        for (var i = 0; i < cps.Count - 1; i++)
        {
            var a = cps[i];
            var b = cps[i + 1];
            if (x < a.X || x > b.X)
                continue;

            var dx = b.X - a.X;
            if (dx <= 0f)
                return a.Y;

            var t = (x - a.X) / dx;
            return a.Y + (b.Y - a.Y) * t;
        }

        return cps[^1].Y;
    }

    /// <summary>
    /// Evenly samples the (world-space) control-point polyline by arc length.
    /// Zero CPs: spread on midline y=1 across [-W/2, W/2].
    /// </summary>
    private static Vec2 SampleControlPath(
        IReadOnlyList<Vec2> cps,
        float width,
        int index,
        int total)
    {
        if (total <= 0)
            return new Vec2(0f, 1f);

        if (cps.Count == 0)
        {
            if (total == 1)
                return new Vec2(0f, 1f);
            var t = index / (float)(total - 1);
            var x = -width * 0.5f + t * width;
            return new Vec2(x, 1f);
        }

        if (cps.Count == 1)
            return cps[0];

        if (total == 1)
            return cps[0];

        var lengths = new float[cps.Count - 1];
        var totalLen = 0f;
        for (var s = 0; s < lengths.Length; s++)
        {
            var dx = cps[s + 1].X - cps[s].X;
            var dy = cps[s + 1].Y - cps[s].Y;
            lengths[s] = MathF.Sqrt(dx * dx + dy * dy);
            totalLen += lengths[s];
        }

        if (totalLen <= 0f)
            return cps[0];

        var target = (index / (float)(total - 1)) * totalLen;
        var walked = 0f;
        for (var s = 0; s < lengths.Length; s++)
        {
            var seg = lengths[s];
            if (walked + seg >= target || s == lengths.Length - 1)
            {
                var localT = seg <= 0f ? 0f : Math.Clamp((target - walked) / seg, 0f, 1f);
                var a = cps[s];
                var b = cps[s + 1];
                return new Vec2(
                    a.X + (b.X - a.X) * localT,
                    a.Y + (b.Y - a.Y) * localT);
            }

            walked += seg;
        }

        return cps[^1];
    }
}
