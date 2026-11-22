namespace Worms.Server.Data.Entities;

public class Map
{
    public string Id { get; set; } = null!;
    public float Width { get; set; }
    public float Height { get; set; }
    public string ControlPointsJson { get; set; } = null!;
}
