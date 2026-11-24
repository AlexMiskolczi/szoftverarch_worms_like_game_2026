using Worms.Server.Data.Entities;

namespace Worms.Server.Data.Repositories.Interfaces;

/// <summary>Persistence for user accounts.</summary>
public interface IUserRepository
{
    /// <summary>Finds a user by username, or null.</summary>
    Task<User?> GetByUsernameAsync(string username);

    /// <summary>True if a user with this username already exists.</summary>
    Task<bool> ExistsAsync(string username);

    /// <summary>Inserts a new user and saves.</summary>
    Task AddAsync(User user);

    /// <summary>Returns all users (no tracking).</summary>
    Task<IReadOnlyList<User>> GetAllAsync();
}
