namespace Worms.Server.Services.Models;

public class MatchJoinInfo
{
    public string MatchId { get; set; } = null!;
    public string Host { get; set; } = null!;
    public int Port { get; set; }
}
