using Worms.Server.Api.Dtos;
using Worms.Server.Data.Entities;
using Worms.Server.Services.Interfaces;

namespace Worms.Server.Api.Endpoints;

/// <summary>HTTP register and login routes.</summary>
public static class AuthEndpoints
{
    /// <summary>Maps POST /api/auth/register and /login.</summary>
    public static void MapAuthEndpoints(this WebApplication app)
    {
        var group = app.MapGroup("/api/auth").WithTags("Auth");

        group.MapPost("/register", async (RegisterRequest req, IAuthService auth) =>
        {
            if (string.IsNullOrWhiteSpace(req.Username) || string.IsNullOrWhiteSpace(req.Password))
                return Results.BadRequest("Username and password are required.");

            var user = await auth.RegisterAsync(req.Username, req.Password);
            return user is null
                ? Results.BadRequest("Username already taken.")
                : Results.Created($"/api/users/{user.Id}", ToResponse(user));
        });

        group.MapPost("/login", async (LoginRequest req, IAuthService auth) =>
        {
            var user = await auth.LoginAsync(req.Username, req.Password);
            return user is null ? Results.Unauthorized() : Results.Ok(ToResponse(user));
        });
    }

    private static UserResponse ToResponse(User user) =>
        new(user.Id, user.Username);
}
