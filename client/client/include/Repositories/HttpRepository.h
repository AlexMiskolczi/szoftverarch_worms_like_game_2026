#pragma once
#include <string>
#include <variant>
#include "DTO/MapDTO.h"
#include "DTO/ChallengeDTO.h"
#include "HttpRequests/HttpReqests.h"

namespace client::repositories {
    class HttpRepository {
    public:

        struct Result {
            bool success;
            std::string error;
            std::optional<std::variant<
                int32_t,
                std::string,
                std::vector<std::pair<int32_t, std::string>>,
                std::vector<std::string>,
                std::pair<std::string, unsigned int>,
                std::vector<dto::ChallengeDTO>,
                dto::MapDTO
            >> data = std::nullopt;
        };

        HttpRepository(const std::string& address, unsigned int port);
        ~HttpRepository();

        Result registerNewUser(const std::string& userName, const std::string& password);
        Result login(const std::string& userName, const std::string& password);
        Result getUsers(int32_t currentUserId);
        Result getMaps();
        Result ChallengeOpponent(
            int fromUserId,
            int opponentUserId,
            const std::string& selectedMap,
            int turnLength,
            int weaponCount
        );

        Result LoadMap(const std::string& mapId);

        Result SaveMap(
            const std::string& mapId,
            int width,
            int height,
            const std::vector<glm::vec2>& controlPoints
        );

        Result getChallenges(int32_t currentUserId);
        Result rejectChallenge(const std::string& challengeId, int32_t currentUserId);
        Result acceptChallenge(const std::string& challengeId, int32_t currentUserId);

    private:
        networking::HttpRequests _client;
    };
}
