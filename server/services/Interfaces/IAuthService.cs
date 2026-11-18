using Worms.Server.Data.Entities;

namespace Worms.Server.Services.Interfaces;

public interface IAuthService
{
    /// <returns>The created user, or null if the username is already taken.</returns>
    Task<User?> RegisterAsync(string username, string password);

    /// <returns>The user, or null if the username or password is wrong.</returns>
    Task<User?> LoginAsync(string username, string password);
}
