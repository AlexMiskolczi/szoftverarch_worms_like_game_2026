namespace Worms.Server.Services.Models;

public class MatchOptions
{
    public const string SectionName = "Match";

    public string Host { get; set; } = "127.0.0.1";
    public int Port { get; set; } = 7777;
}
