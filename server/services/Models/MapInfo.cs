namespace Worms.Server.Services.Models;

public class MapInfo
{
    public string Id { get; init; } = null!;
    public float Width { get; init; }
    public float Height { get; init; }
    public IReadOnlyList<ControlPoint> ControlPoints { get; init; } = [];
}
