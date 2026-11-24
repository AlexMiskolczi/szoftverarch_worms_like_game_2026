namespace Worms.Server.Services.Models;

/// <summary>Connection info clients use after challenge accept.</summary>
public class MatchJoinInfo
{
    public string MatchId { get; set; } = null!;
    public string Host { get; set; } = null!;
    public int Port { get; set; }
}
