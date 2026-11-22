using Worms.Server.Services.Interfaces;
using Worms.Server.Services.Models.Network;

namespace Worms.Server.Services.Implementations;

/// <summary>Ingress adapter from MatchTransport into ActiveMatchService.</summary>
public sealed class MatchMessageHandler(IActiveMatchService matches)
{
    /// <summary>Forwards a deserialized NetworkEvent to the match service.</summary>
    public void Handle(int userId, string matchId, NetworkEvent ev) =>
        matches.HandleMessage(userId, matchId, ev);
}
