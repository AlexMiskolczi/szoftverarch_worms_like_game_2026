using Worms.Server.Data.Entities;

namespace Worms.Server.Data.Repositories.Interfaces;

public interface IUserRepository
{
    Task<User?> GetByUsernameAsync(string username);
    Task<bool> ExistsAsync(string username);
    Task AddAsync(User user);
    Task<IReadOnlyList<User>> GetAllAsync();
}
