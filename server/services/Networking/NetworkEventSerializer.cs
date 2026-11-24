using System.Buffers.Binary;
using System.Text;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Networking;

/// <summary>Binary framing matching client EventSerializer.h (little-endian POD + uint16 string length).</summary>
public static class NetworkEventSerializer
{
    /// <summary>Encodes a NetworkEvent to wire bytes (type byte + payload).</summary>
    public static byte[] Serialize(NetworkEvent ev)
    {
        using var ms = new MemoryStream();
        using var w = new BinaryWriter(ms);
        w.Write((byte)ev.Type);

        switch (ev)
        {
            case SpawnProjectileEvent e:
                WriteVec2(w, e.StartPosition);
                WriteVec2(w, e.Direction);
                w.Write(e.Velocity);
                w.Write(e.IgnoreEntity);
                w.Write(e.Damage);
                WriteString(w, e.Texture);
                break;
            case SpawnHitFieldEvent e:
                WriteVec2(w, e.StartPosition);
                w.Write(e.Radius);
                w.Write(e.IgnoreEntity);
                w.Write(e.Damage);
                break;
            case DestroyEntityEvent e:
                w.Write(e.EntityId);
                break;
            case SpawnWeaponEvent e:
                WriteVec2(w, e.Position);
                w.Write(e.WeaponId);
                w.Write(e.EntityId);
                break;
            case PlayerEntitySnapshotEvent e:
                w.Write(e.EntityId);
                WriteVec2(w, e.Position);
                w.Write(e.Health);
                w.Write(e.CurrentAnimationTime);
                w.Write(e.AnimationType);
                w.Write(e.FacingRight);
                w.Write(e.WeaponAnimationTime);
                w.Write(e.WeaponAnimationType);
                break;
            case WeaponPickupEvent e:
                w.Write(e.PlayerEntityId);
                w.Write(e.WeaponEntityId);
                break;
            case CharacterSelectedEvent e:
                w.Write(e.CharacterIndex);
                w.Write(e.Speed);
                w.Write(e.JumpSpeed);
                w.Write(e.Health);
                break;
            case ReadyEvent e:
                w.Write(e.PlayerId);
                break;
            case StartRoundEvent e:
                w.Write(e.PlayerId);
                break;
            case EndRoundEvent e:
                w.Write(e.PlayerId);
                break;
            case EndGameEvent e:
                w.Write(e.Win);
                break;
            case InitEvent e:
                w.Write(e.PlayerEntityId);
                w.Write(e.PlayerCharacterIndex);
                WriteVec2(w, e.PlayerPosition);
                w.Write(e.OpponentEntityId);
                w.Write(e.OpponentCharacterIndex);
                WriteVec2(w, e.OpponentPosition);
                break;
            default:
                throw new InvalidOperationException($"Unknown event {ev.GetType().Name}");
        }

        return ms.ToArray();
    }

    /// <summary>Decodes wire bytes; returns null on empty, unknown type, or truncated payload.</summary>
    public static NetworkEvent? Deserialize(ReadOnlySpan<byte> data)
    {
        if (data.Length < 1)
            return null;

        var type = (NetworkEventType)data[0];
        var r = new SpanReader(data[1..]);

        try
        {
            return type switch
            {
                NetworkEventType.SpawnProjectile => new SpawnProjectileEvent(
                    r.ReadVec2(), r.ReadVec2(), r.ReadFloat(), r.ReadULong(), r.ReadFloat(), r.ReadString()),
                NetworkEventType.SpawnHitField => new SpawnHitFieldEvent(
                    r.ReadVec2(), r.ReadFloat(), r.ReadULong(), r.ReadFloat()),
                NetworkEventType.DestroyEntity => new DestroyEntityEvent(r.ReadULong()),
                NetworkEventType.SpawnWeapon => new SpawnWeaponEvent(
                    r.ReadVec2(), r.ReadUInt(), r.ReadULong()),
                NetworkEventType.PlayerEntitySnapshot => new PlayerEntitySnapshotEvent(
                    r.ReadULong(), r.ReadVec2(), r.ReadFloat(), r.ReadFloat(),
                    r.ReadByte(), r.ReadBool(), r.ReadFloat(), r.ReadByte()),
                NetworkEventType.WeaponPickup => new WeaponPickupEvent(r.ReadULong(), r.ReadULong()),
                NetworkEventType.CharacterSelected => new CharacterSelectedEvent(
                    r.ReadUInt(), r.ReadFloat(), r.ReadFloat(), r.ReadFloat()),
                NetworkEventType.Ready => new ReadyEvent(r.ReadULong()),
                NetworkEventType.StartRound => new StartRoundEvent(r.ReadULong()),
                NetworkEventType.EndRound => new EndRoundEvent(r.ReadULong()),
                NetworkEventType.EndGame => new EndGameEvent(r.ReadBool()),
                NetworkEventType.Init => new InitEvent(
                    r.ReadULong(), r.ReadUInt(), r.ReadVec2(),
                    r.ReadULong(), r.ReadUInt(), r.ReadVec2()),
                _ => null
            };
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Writes two little-endian floats.</summary>
    private static void WriteVec2(BinaryWriter w, Vec2 v)
    {
        w.Write(v.X);
        w.Write(v.Y);
    }

    /// <summary>Writes uint16 length then UTF-8 bytes (client string format).</summary>
    private static void WriteString(BinaryWriter w, string s)
    {
        var bytes = Encoding.UTF8.GetBytes(s);
        w.Write((ushort)bytes.Length);
        w.Write(bytes);
    }

    /// <summary>Sequential little-endian reader over a packet payload span.</summary>
    private ref struct SpanReader(ReadOnlySpan<byte> data)
    {
        private ReadOnlySpan<byte> _data = data;

        public byte ReadByte()
        {
            var v = _data[0];
            _data = _data[1..];
            return v;
        }

        public bool ReadBool() => ReadByte() != 0;

        public float ReadFloat()
        {
            var v = BinaryPrimitives.ReadSingleLittleEndian(_data);
            _data = _data[4..];
            return v;
        }

        public uint ReadUInt()
        {
            var v = BinaryPrimitives.ReadUInt32LittleEndian(_data);
            _data = _data[4..];
            return v;
        }

        public ulong ReadULong()
        {
            var v = BinaryPrimitives.ReadUInt64LittleEndian(_data);
            _data = _data[8..];
            return v;
        }

        public Vec2 ReadVec2() => new(ReadFloat(), ReadFloat());

        public string ReadString()
        {
            var len = BinaryPrimitives.ReadUInt16LittleEndian(_data);
            _data = _data[2..];
            var s = Encoding.UTF8.GetString(_data[..len]);
            _data = _data[len..];
            return s;
        }
    }
}
