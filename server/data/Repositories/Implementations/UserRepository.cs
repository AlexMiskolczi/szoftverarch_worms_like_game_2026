using Microsoft.EntityFrameworkCore;
using Worms.Server.Data.Context;
using Worms.Server.Data.Entities;
using Worms.Server.Data.Repositories.Interfaces;

namespace Worms.Server.Data.Repositories.Implementations;

/// <summary>EF Core implementation of <see cref="IUserRepository"/>.</summary>
public class UserRepository(WormsDbContext db) : IUserRepository
{
    /// <inheritdoc />
    public Task<User?> GetByUsernameAsync(string username) =>
        db.Users.FirstOrDefaultAsync(u => u.Username == username);

    /// <inheritdoc />
    public Task<bool> ExistsAsync(string username) =>
        db.Users.AnyAsync(u => u.Username == username);

    /// <inheritdoc />
    public async Task AddAsync(User user)
    {
        db.Users.Add(user);
        await db.SaveChangesAsync();
    }

    /// <inheritdoc />
    public async Task<IReadOnlyList<User>> GetAllAsync() =>
        await db.Users.AsNoTracking().ToListAsync();
}
