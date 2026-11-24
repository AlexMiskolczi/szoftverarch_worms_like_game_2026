using Microsoft.EntityFrameworkCore;
using Worms.Server.Data.Entities;

namespace Worms.Server.Data.Context;

public class WormsDbContext(DbContextOptions<WormsDbContext> options) : DbContext(options)
{
    public DbSet<User> Users => Set<User>();
    public DbSet<Map> Maps => Set<Map>();

    protected override void OnModelCreating(ModelBuilder modelBuilder)
    {
        modelBuilder.Entity<User>(user =>
        {
            user.Property(u => u.Username).HasMaxLength(32).IsRequired();
            user.Property(u => u.Password).HasMaxLength(128).IsRequired();
            user.HasIndex(u => u.Username).IsUnique();
        });

        modelBuilder.Entity<Map>(map =>
        {
            map.HasKey(m => m.Id);
            map.Property(m => m.Id).HasMaxLength(64).IsRequired();
            map.Property(m => m.ControlPointsJson).HasMaxLength(4000).IsRequired();

            map.HasData(new Map
            {
                Id = "default",
                Width = 20f,
                Height = 20f,
                ControlPointsJson =
                    """[{"x":0,"y":4},{"x":5,"y":8},{"x":10,"y":5},{"x":15,"y":10},{"x":20,"y":6}]"""
            });
        });
    }
}
