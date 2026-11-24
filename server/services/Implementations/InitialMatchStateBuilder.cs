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

    /// <summary>Requires both character selections; places players and weapons on the map.</summary>
    public BuiltState Build(ActiveMatch match, MapInfo map)
    {
        var aSel = match.PlayerASelection
            ?? throw new InvalidOperationException("Player A selection missing");
        var bSel = match.PlayerBSelection
            ?? throw new InvalidOperationException("Player B selection missing");

        var aId = match.EntityIds.Next();
        var bId = match.EntityIds.Next();

        var aPos = new Vec2(-map.Width * 0.25f, 1f);
        var bPos = new Vec2(map.Width * 0.25f, 1f);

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
            var pos = SampleControlPath(map.ControlPoints, map.Width, i, count);
            // Client weaponConfig.json only defines ids 1 and 2.
            var weaponId = (uint)(i % 2) + 1;
            weapons.Add(new SpawnWeaponEvent(pos, weaponId, match.EntityIds.Next()));
        }

        return new BuiltState(forA, forB, weapons, aId, bId);
    }

    /// <summary>
    /// Evenly samples the control-point polyline by arc length.
    /// Zero CPs: spread on midline y=1; one CP: that point; else interpolate along the path.
    /// </summary>
    private static Vec2 SampleControlPath(
        IReadOnlyList<ControlPoint> cps,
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
            return new Vec2(cps[0].X, cps[0].Y);

        if (total == 1)
            return new Vec2(cps[0].X, cps[0].Y);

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
            return new Vec2(cps[0].X, cps[0].Y);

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

        var last = cps[^1];
        return new Vec2(last.X, last.Y);
    }
}
