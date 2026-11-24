namespace Worms.Server.Services.Models.Network;

/// <summary>Base type for match NetworkEvents (type tag matches client variant index).</summary>
public abstract record NetworkEvent(NetworkEventType Type);

/// <summary>2D float vector as used on the wire.</summary>
public record Vec2(float X, float Y);

/// <summary>Spawn a projectile (direction, speed, damage, texture).</summary>
public record SpawnProjectileEvent(
    Vec2 StartPosition,
    Vec2 Direction,
    float Velocity,
    ulong IgnoreEntity,
    float Damage,
    string Texture) : NetworkEvent(NetworkEventType.SpawnProjectile);

/// <summary>Spawn an area hit field.</summary>
public record SpawnHitFieldEvent(
    Vec2 StartPosition,
    float Radius,
    ulong IgnoreEntity,
    float Damage) : NetworkEvent(NetworkEventType.SpawnHitField);

/// <summary>Destroy an entity by id.</summary>
public record DestroyEntityEvent(ulong EntityId) : NetworkEvent(NetworkEventType.DestroyEntity);

/// <summary>Spawn a pickup weapon at a map position.</summary>
public record SpawnWeaponEvent(
    Vec2 Position,
    uint WeaponId,
    ulong EntityId) : NetworkEvent(NetworkEventType.SpawnWeapon);

/// <summary>Periodic player transform/animation/health snapshot for relay.</summary>
public record PlayerEntitySnapshotEvent(
    ulong EntityId,
    Vec2 Position,
    float Health,
    float CurrentAnimationTime,
    byte AnimationType,
    bool FacingRight,
    float WeaponAnimationTime,
    byte WeaponAnimationType) : NetworkEvent(NetworkEventType.PlayerEntitySnapshot);

/// <summary>Player picked up a weapon entity.</summary>
public record WeaponPickupEvent(
    ulong PlayerEntityId,
    ulong WeaponEntityId) : NetworkEvent(NetworkEventType.WeaponPickup);

/// <summary>Character pick during CharacterSelect.</summary>
public record CharacterSelectedEvent(
    uint CharacterIndex,
    float Speed,
    float JumpSpeed,
    float Health) : NetworkEvent(NetworkEventType.CharacterSelected);

/// <summary>Player ready after Init.</summary>
public record ReadyEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.Ready);

/// <summary>Server starts a player's turn.</summary>
public record StartRoundEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.StartRound);

/// <summary>Active player ends their turn.</summary>
public record EndRoundEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.EndRound);

/// <summary>Match over; Win is from the recipient's perspective when sent.</summary>
public record EndGameEvent(bool Win) : NetworkEvent(NetworkEventType.EndGame);

/// <summary>Per-player init: self and opponent entity ids, characters, spawn positions.</summary>
public record InitEvent(
    ulong PlayerEntityId,
    uint PlayerCharacterIndex,
    Vec2 PlayerPosition,
    ulong OpponentEntityId,
    uint OpponentCharacterIndex,
    Vec2 OpponentPosition) : NetworkEvent(NetworkEventType.Init);
