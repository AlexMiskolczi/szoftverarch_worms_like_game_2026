#include "Model/Alg/Chaikin.h"

namespace client::model::alg::chaikin {

    std::vector<glm::vec2> chaikinSmooth(const std::vector<glm::vec2>& points, uint32_t iterations) {
        if (points.size() < 3 || iterations == 0) {
            return points;
        }

        std::vector<glm::vec2> result = points;

        for (uint32_t iteration = 0; iteration < iterations; ++iteration) {
            std::vector<glm::vec2> smoothed;

            smoothed.reserve(result.size() * 2);
            smoothed.push_back(result.front());

            for (size_t i = 0; i + 1 < result.size(); ++i) {
                const auto& p0 = result[i];
                const auto& p1 = result[i + 1];

                glm::vec2 q = 0.75f * p0 + 0.25f * p1;
                glm::vec2 r = 0.25f * p0 + 0.75f * p1;

                smoothed.push_back(q);
                smoothed.push_back(r);
            }

            smoothed.push_back(result.back());

            result = std::move(smoothed);
        }

        return result;
    }
}