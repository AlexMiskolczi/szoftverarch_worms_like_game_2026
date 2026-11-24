namespace Worms.Server.Api.Dtos;

/// <summary>Terrain control point in map space.</summary>
public record ControlPointDto(float X, float Y);

/// <summary>Map payload for list/create/update over HTTP.</summary>
public record MapDto(
    string Id,
    float Width,
    float Height,
    IReadOnlyList<ControlPointDto> ControlPoints);
