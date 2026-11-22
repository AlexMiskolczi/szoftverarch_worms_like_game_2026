namespace Worms.Server.Services.Models.Network;

/// <summary>Matches client NetworkEvent std::variant index order (EventTypes.h / EventSerializer).</summary>
public enum NetworkEventType : byte
{
    SpawnProjectile = 0,
    SpawnHitField = 1,
    DestroyEntity = 2,
    SpawnWeapon = 3,
    PlayerEntitySnapshot = 4,
    WeaponPickup = 5,
    CharacterSelected = 6,
    Ready = 7,
    StartRound = 8,
    EndRound = 9,
    EndGame = 10,
    Init = 11
}
