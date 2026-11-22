namespace Worms.Server.Api.Dtos;

public record ControlPointDto(float X, float Y);

public record MapDto(
    string Id,
    float Width,
    float Height,
    IReadOnlyList<ControlPointDto> ControlPoints);
