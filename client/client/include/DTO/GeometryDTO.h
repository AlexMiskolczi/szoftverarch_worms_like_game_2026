#pragma once
#include <cstdint>
#include <vector>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace client::dto {
	struct GeometryDTO {
		uint64_t id;
		std::vector<glm::vec2> vertexes;
		std::vector<glm::vec2> uvs;
		std::vector<uint32_t> indices;
	};
}
