using Worms.Server.Data.Entities;

namespace Worms.Server.Services.Interfaces;

/// <summary>User registration and login.</summary>
public interface IAuthService
{
    /// <summary>Creates a user, or null if the username is already taken.</summary>
    Task<User?> RegisterAsync(string username, string password);

    /// <summary>Authenticates credentials; null if username or password is wrong.</summary>
    Task<User?> LoginAsync(string username, string password);
}
