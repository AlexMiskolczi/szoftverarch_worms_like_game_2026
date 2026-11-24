using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Models;

/// <summary>High-level match phase for ActiveMatchService.</summary>
public enum ActiveMatchPhase
{
    WaitingForPeers,
    CharacterSelect,
    InProgress,
    Finished
}

/// <summary>Mutable in-memory state for one two-player match.</summary>
public sealed class ActiveMatch
{
    public required string MatchId { get; init; }
    public required int PlayerAUserId { get; init; }
    public required int PlayerBUserId { get; init; }
    public required string MapId { get; init; }
    public required int WeaponCount { get; init; }

    public ActiveMatchPhase Phase { get; set; } = ActiveMatchPhase.WaitingForPeers;

    public bool PlayerAConnected { get; set; }
    public bool PlayerBConnected { get; set; }

    public CharacterSelectedEvent? PlayerASelection { get; set; }
    public CharacterSelectedEvent? PlayerBSelection { get; set; }

    public bool PlayerAReady { get; set; }
    public bool PlayerBReady { get; set; }

    public ulong? PlayerAEntityId { get; set; }
    public ulong? PlayerBEntityId { get; set; }

    public ulong? ActivePlayerEntityId { get; set; }

    public float? PlayerAHealth { get; set; }
    public float? PlayerBHealth { get; set; }

    public EntityIdAllocator EntityIds { get; } = new();
}
