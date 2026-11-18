using Microsoft.EntityFrameworkCore;
using Worms.Server.Data.Context;
using Worms.Server.Data.Entities;
using Worms.Server.Data.Repositories.Interfaces;

namespace Worms.Server.Data.Repositories.Implementations;

public class UserRepository(WormsDbContext db) : IUserRepository
{
    public Task<User?> GetByUsernameAsync(string username) =>
        db.Users.FirstOrDefaultAsync(u => u.Username == username);

    public Task<bool> ExistsAsync(string username) =>
        db.Users.AnyAsync(u => u.Username == username);

    public async Task AddAsync(User user)
    {
        db.Users.Add(user);
        await db.SaveChangesAsync();
    }

    public async Task<IReadOnlyList<User>> GetAllAsync() =>
        await db.Users.AsNoTracking().ToListAsync();
}
