using Worms.Server.Services.Models;

namespace Worms.Server.Data.Repositories.Interfaces;

/// <summary>Persistence for map definitions.</summary>
public interface IMapRepository
{
    /// <summary>Returns every stored map as domain <see cref="MapInfo"/>.</summary>
    Task<IReadOnlyList<MapInfo>> GetAllAsync();

    /// <summary>Loads one map by id, or null.</summary>
    Task<MapInfo?> GetByIdAsync(string id);

    /// <summary>Inserts or updates a map; Created is true on insert.</summary>
    Task<(MapInfo Map, bool Created)> UpsertAsync(MapInfo map);
}
