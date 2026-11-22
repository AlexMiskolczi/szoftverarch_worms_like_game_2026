using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Interfaces;

public interface IMatchTransport
{
    void SendTo(int userId, NetworkEvent ev);
    void SendToMatch(string matchId, NetworkEvent ev);
}
