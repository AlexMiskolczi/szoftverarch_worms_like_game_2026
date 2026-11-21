#pragma once
#include <string>

namespace client::dto {
    struct ChallengeDTO {
        std::string id;
        std::string opponent;
        std::string mapId;
        int turnSeconds;
        int weaponCount;
    };
}
