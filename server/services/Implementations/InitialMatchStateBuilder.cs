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
        var count = Math.Min(match.WeaponCount, map.ControlPoints.Count);
        for (var i = 0; i < count; i++)
        {
            var cp = map.ControlPoints[i];
            weapons.Add(new SpawnWeaponEvent(
                new Vec2(cp.X, cp.Y),
                (uint)(i + 1),
                match.EntityIds.Next()));
        }

        return new BuiltState(forA, forB, weapons, aId, bId);
    }
}
