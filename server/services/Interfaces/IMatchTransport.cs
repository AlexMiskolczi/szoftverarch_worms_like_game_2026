using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Interfaces;

/// <summary>Outbound match messaging over ENet.</summary>
public interface IMatchTransport
{
    /// <summary>Sends an event to one connected user.</summary>
    void SendTo(int userId, NetworkEvent ev);

    /// <summary>Sends an event to every user in a match.</summary>
    void SendToMatch(string matchId, NetworkEvent ev);
}
