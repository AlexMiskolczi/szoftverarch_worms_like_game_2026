using Worms.Server.Api.Dtos;
using Worms.Server.Data.Entities;
using Worms.Server.Services.Interfaces;

namespace Worms.Server.Api.Endpoints;

public static class AuthEndpoints
{
    public static void MapAuthEndpoints(this WebApplication app)
    {
        var group = app.MapGroup("/api/auth").WithTags("Auth");

        group.MapPost("/register", async (RegisterRequest req, IAuthService auth) =>
        {
            if (string.IsNullOrWhiteSpace(req.Username) || string.IsNullOrWhiteSpace(req.Email) || string.IsNullOrWhiteSpace(req.Password))
                return Results.BadRequest("Username, email and password are required.");

            var user = await auth.RegisterAsync(req.Username, req.Email, req.Password);
            return user is null
                ? Results.BadRequest("Username or email already taken.")
                : Results.Created($"/api/users/{user.Id}", ToResponse(user));
        });

        group.MapPost("/login", async (LoginRequest req, IAuthService auth) =>
        {
            var user = await auth.LoginAsync(req.Username, req.Password);
            return user is null ? Results.Unauthorized() : Results.Ok(ToResponse(user));
        });
    }

    private static UserResponse ToResponse(User user) =>
        new(user.Id, user.Username, user.Email, user.CreatedAt);
}
