namespace Worms.Server.Services.Models.Network;

/// <summary>uint32 sequence from 3, packed as high 32 bits of uint64 (client registration seed).</summary>
public sealed class EntityIdAllocator
{
    private uint _next = 3;

    /// <summary>Allocates the next entity id (seq starting at 3, high 32 bits).</summary>
    public ulong Next()
    {
        var seq = _next++;
        return ((ulong)seq) << 32;
    }
}
