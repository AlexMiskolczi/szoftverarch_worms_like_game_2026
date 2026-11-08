#pragma once
#include <vector>
#include <glm/vec2.hpp>

namespace client::model::alg::chaikin {
    // will double the points in every iteration,use carefully
    std::vector<glm::vec2> chaikinSmooth(const std::vector<glm::vec2>& points,uint32_t iterations = 2);
}
