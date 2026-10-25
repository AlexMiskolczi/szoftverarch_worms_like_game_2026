using Microsoft.EntityFrameworkCore;
using Worms.Server.Data.Entities;

namespace Worms.Server.Data.Context;

public class WormsDbContext(DbContextOptions<WormsDbContext> options) : DbContext(options)
{
    public DbSet<User> Users => Set<User>();

    protected override void OnModelCreating(ModelBuilder modelBuilder)
    {
        modelBuilder.Entity<User>(user =>
        {
            user.Property(u => u.Username).HasMaxLength(32).IsRequired();
            user.Property(u => u.Email).HasMaxLength(256).IsRequired();
            user.Property(u => u.Password).HasMaxLength(128).IsRequired();
            user.Property(u => u.CreatedAt).HasDefaultValueSql("SYSUTCDATETIME()");

            user.HasIndex(u => u.Username).IsUnique();
            user.HasIndex(u => u.Email).IsUnique();
        });
    }
}
