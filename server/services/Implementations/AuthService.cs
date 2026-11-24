using Worms.Server.Data.Entities;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Interfaces;

namespace Worms.Server.Services.Implementations;

/// <summary>Auth against the user repository (plain password compare).</summary>
public class AuthService(IUserRepository users) : IAuthService
{
    /// <inheritdoc />
    public async Task<User?> RegisterAsync(string username, string password)
    {
        if (await users.ExistsAsync(username)) return null;

        var user = new User { Username = username, Password = password };
        await users.AddAsync(user);
        return user;
    }

    /// <inheritdoc />
    public async Task<User?> LoginAsync(string username, string password)
    {
        var user = await users.GetByUsernameAsync(username);
        return user is not null && user.Password == password ? user : null;
    }
}
