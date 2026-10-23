using Worms.Server.Data.Entities;

namespace Worms.Server.Data.Repositories.Interfaces;

public interface IUserRepository
{
    Task<User?> GetByUsernameAsync(string username);
    Task<bool> ExistsAsync(string username, string email);
    Task AddAsync(User user);
}
