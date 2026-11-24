using Worms.Server.Data.Repositories.Interfaces;

namespace Worms.Server.Api.Endpoints;

/// <summary>HTTP user listing routes.</summary>
public static class UserEndpoints
{
    /// <summary>Maps GET /api/users.</summary>
    public static void MapUserEndpoints(this WebApplication app)
    {
        app.MapGet("/api/users", async (IUserRepository users) =>
        {
            var list = await users.GetAllAsync();
            return Results.Ok(list.Select(u => new { id = u.Id, username = u.Username }));
        }).WithTags("Users");
    }
}
