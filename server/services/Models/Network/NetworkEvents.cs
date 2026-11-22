namespace Worms.Server.Services.Models.Network;

public abstract record NetworkEvent(NetworkEventType Type);

public record Vec2(float X, float Y);

public record SpawnProjectileEvent(
    Vec2 StartPosition,
    Vec2 Direction,
    float Velocity,
    ulong IgnoreEntity,
    float Damage,
    string Texture) : NetworkEvent(NetworkEventType.SpawnProjectile);

public record SpawnHitFieldEvent(
    Vec2 StartPosition,
    float Radius,
    ulong IgnoreEntity,
    float Damage) : NetworkEvent(NetworkEventType.SpawnHitField);

public record DestroyEntityEvent(ulong EntityId) : NetworkEvent(NetworkEventType.DestroyEntity);

public record SpawnWeaponEvent(
    Vec2 Position,
    uint WeaponId,
    ulong EntityId) : NetworkEvent(NetworkEventType.SpawnWeapon);

public record PlayerEntitySnapshotEvent(
    ulong EntityId,
    Vec2 Position,
    float Health,
    float CurrentAnimationTime,
    byte AnimationType,
    bool FacingRight,
    float WeaponAnimationTime,
    byte WeaponAnimationType) : NetworkEvent(NetworkEventType.PlayerEntitySnapshot);

public record WeaponPickupEvent(
    ulong PlayerEntityId,
    ulong WeaponEntityId) : NetworkEvent(NetworkEventType.WeaponPickup);

public record CharacterSelectedEvent(
    uint CharacterIndex,
    float Speed,
    float JumpSpeed,
    float Health) : NetworkEvent(NetworkEventType.CharacterSelected);

public record ReadyEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.Ready);

public record StartRoundEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.StartRound);

public record EndRoundEvent(ulong PlayerId) : NetworkEvent(NetworkEventType.EndRound);

public record EndGameEvent(bool Win) : NetworkEvent(NetworkEventType.EndGame);

public record InitEvent(
    ulong PlayerEntityId,
    uint PlayerCharacterIndex,
    Vec2 PlayerPosition,
    ulong OpponentEntityId,
    uint OpponentCharacterIndex,
    Vec2 OpponentPosition) : NetworkEvent(NetworkEventType.Init);
