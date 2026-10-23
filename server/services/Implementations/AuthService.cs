using Worms.Server.Data.Entities;
using Worms.Server.Data.Repositories.Interfaces;
using Worms.Server.Services.Interfaces;

namespace Worms.Server.Services.Implementations;

public class AuthService(IUserRepository users) : IAuthService
{
    public async Task<User?> RegisterAsync(string username, string email, string password)
    {
        if (await users.ExistsAsync(username, email)) return null;

        var user = new User { Username = username, Email = email, Password = password };
        await users.AddAsync(user);
        return user;
    }

    public async Task<User?> LoginAsync(string username, string password)
    {
        var user = await users.GetByUsernameAsync(username);
        return user is not null && user.Password == password ? user : null;
    }
}
