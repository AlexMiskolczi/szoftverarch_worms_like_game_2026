#include "Repositories/HttpRepository.h"

#include <glm/vec2.hpp>

#include "nlohmann/json.hpp"

namespace client::repositories {
    HttpRepository::HttpRepository(const std::string &address, unsigned int port): _client(address, port) {}
    HttpRepository::~HttpRepository() = default;

    HttpRepository::Result HttpRepository::login(const std::string &userName, const std::string &password) {

        nlohmann::json payload = nlohmann::json::object();
        payload["username"] = userName;
        payload["password"] = password;

        auto response = _client.post("/api/auth/login", payload.dump());
        if (!response.success) {
            return {false, response.msg};
        }

        try {
            auto id = nlohmann::json::parse(response.msg)["id"].get<int32_t>();
            return {true, "", id};
        } catch (...) {
            return {false, response.msg};
        }
    }

    HttpRepository::Result HttpRepository::registerNewUser(const std::string &userName, const std::string &password) {
        nlohmann::json payload = nlohmann::json::object();
        payload["username"] = userName;
        payload["password"] = password;

        auto response = _client.post("/api/auth/register", payload.dump());
        if (!response.success) {
            return {false, response.msg};
        }

        return {true, ""};
    }

    HttpRepository::Result HttpRepository::getUsers(int32_t currentUserId) {
        auto response = _client.get("/api/users");
        if (!response.success) {
            return {false, response.msg};
        }

        try {
            std::vector<std::pair<int32_t, std::string>> idNamePairs;
            auto parsedResult = nlohmann::json::parse(response.msg);

            for (const auto& item : parsedResult) {
                auto id = item["id"].get<int32_t>();
                auto userName = item["username"].get<std::string>();
                if (id != currentUserId) {
                    idNamePairs.emplace_back(id, userName);
                }
            }

            return {true, "", idNamePairs};
        } catch (...) {
            return {false, ""};
        }
    }

    HttpRepository::Result HttpRepository::getMaps() {
        auto response = _client.get("/api/maps");
        if (!response.success) {
            return {false, response.msg};
        }

        try {
            std::vector<std::string> maps;
            auto parsedResponse = nlohmann::json::parse(response.msg);
            for (const auto& item : parsedResponse["maps"]) {
                maps.emplace_back(item["id"].get<std::string>());
            }

            return {true, "", maps};

        }catch (...) {
            return {false, ""};
        }
    }

    HttpRepository::Result HttpRepository::ChallengeOpponent(
        int fromUserId,
        int opponentUserId,
        const std::string &selectedMap,
        int turnLength,
        int weaponCount
    ) {
        auto payload = nlohmann::json::object();
        payload["fromUserId"] = fromUserId;
        payload["toUserId"] = opponentUserId;
        payload["mapId"] = selectedMap;
        payload["turnSeconds"] = turnLength;
        payload["weaponCount"] = weaponCount;

        auto response = _client.post("/api/lobby/challenges", payload.dump());
        try {
            if (!response.success) {
                return {false,  ""};
            }

            auto parsedResponse = nlohmann::json::parse(response.msg);
            auto status = parsedResponse["status"].get<std::string>();

            if (status == "Expired" || status == "Rejected") {
                return {false, ""};
            }

            if (status == "Accepted") {
                auto matchHost = parsedResponse["match"]["host"].get<std::string>();
                auto matchPort = parsedResponse["match"]["port"].get<unsigned int>();

                return {true, "", std::make_pair(matchHost, matchPort)};
            }

            return {true, ""};
        } catch (...) {
            return {false, ""};
        }
    }


    HttpRepository::Result HttpRepository::LoadMap(const std::string &mapId) {
        try {
            auto response = _client.get("/api/map?mapId=" + mapId);
            if (!response.success) {
                return {false, response.msg};
            }
            auto parsedResult = nlohmann::json::parse(response.msg)["map"];

            auto width = parsedResult["width"].get<int>();
            auto height = parsedResult["height"].get<int>();
            std::vector<glm::vec2> points;
            for (const auto& item: parsedResult["controlPoints"]) {
                points.emplace_back(item["x"].get<float>(), item["y"].get<float>());
            }



            return {true, "", dto::MapDTO{width, height, points}};

        } catch (...) {
            return {false, ""};
        }
    }

    HttpRepository::Result HttpRepository::SaveMap(
    const std::string& mapId,
    int width,
    int height,
    const std::vector<glm::vec2>& controlPoints
) {
        try {
            auto payload = nlohmann::json::object();

            payload["id"] = mapId;
            payload["width"] = width;
            payload["height"] = height;
            payload["controlPoints"] = nlohmann::json::array();

            for (const auto& point : controlPoints) {
                payload["controlPoints"].push_back({
                    {"x", point.x},
                    {"y", point.y}
                });
            }

            auto response = _client.post(
                "/api/maps",
                payload.dump()
            );

            if (!response.success) {
                return {false, response.msg};
            }

            return {true, ""};

        } catch (const std::exception& e) {
            return {false, e.what()};
        }
    }


    HttpRepository::Result HttpRepository::getChallenges(int32_t currentUserId) {
        auto usersResult = getUsers(currentUserId);
        if (!usersResult.success) {
            return {false, ""};
        }
        try {
            auto users = std::get<std::vector<std::pair<int32_t, std::string>>>(usersResult.data.value());
            auto response = _client.get("/api/lobby/challenges?userId=" + std::to_string(currentUserId));
            if (!response.success) {
                return {false, response.msg};
            }
            auto parsedResult = nlohmann::json::parse(response.msg);

            std::vector<dto::ChallengeDTO> challenges;
            for (const auto& item: parsedResult["challenges"]) {

                auto userIdForItem = item["fromUserId"].get<int32_t>();
                auto userNameIt = std::ranges::find_if(
                    users.begin(), users.end(),
                    [userIdForItem](const auto& user) {
                   return userIdForItem == user.first;
                });

                if (userNameIt == users.end()) {
                    throw std::runtime_error("User does not exist!");
                }

                challenges.emplace_back(
                    item["challengeId"].get<std::string>(),
                    userNameIt->second,
                    item["mapId"].get<std::string>(),
                    item["turnSeconds"].get<int>(),
                    item["weaponCount"].get<int>()
                );
            }

            return {true, "", challenges};

        } catch (...) {
            return {false, ""};
        }
    }


    HttpRepository::Result HttpRepository::rejectChallenge(const std::string &challengeId, int32_t currentUserId) {
        auto payload = nlohmann::json::object();
        payload["userId"] = currentUserId;

        std::string url = std::string("/api/lobby/challenges/") + challengeId + "/reject";
        auto response = _client.post(url, payload.dump());
        if (!response.success) {
            return {false, ""};
        }
        return {true, ""};
    }

    HttpRepository::Result HttpRepository::acceptChallenge(const std::string &challengeId, int32_t currentUserId) {
        auto payload = nlohmann::json::object();
        payload["userId"] = currentUserId;

        std::string url = std::string("/api/lobby/challenges/") + challengeId + "/accept";
        auto response = _client.post(url, payload.dump());
        if (!response.success) {
            return {false, ""};
        }
        try {
            auto parsedResponse = nlohmann::json::parse(response.msg);
            auto matchHost = parsedResponse["match"]["host"].get<std::string>();
            auto matchPort = parsedResponse["match"]["port"].get<unsigned int>();

            return {true, "", std::make_pair(matchHost, matchPort)};
        } catch (...) {
            return {false, ""};
        }



    }
}
