namespace Worms.Server.Api.Dtos;

public record UserResponse(int Id, string Username, string Email, DateTime CreatedAt);
