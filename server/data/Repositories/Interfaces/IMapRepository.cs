using Worms.Server.Services.Models;

namespace Worms.Server.Data.Repositories.Interfaces;

public interface IMapRepository
{
    Task<IReadOnlyList<MapInfo>> GetAllAsync();
    Task<MapInfo?> GetByIdAsync(string id);
    Task<(MapInfo Map, bool Created)> UpsertAsync(MapInfo map);
}
