#pragma once
#include <memory>
#include <string>
#include <variant>

#include "DTO/GeometryDTO.h"
#include "DTO/TextureDTO.h"
#include "Renderable/Renderable.h"
#include <boost/lockfree/queue.hpp>

#include "DTO/RenderStateDTO.h"


namespace client::model {
	class GameModel {
	public:
		explicit GameModel();
		~GameModel() = default;

		void setRenderState(std::shared_ptr<dto::RenderState> renderState);
		std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO>> init();

		void update();


	private:
		float _width;
		float _height;

		dto::StaticRenderInstanceDTO _testing;
		std::shared_ptr<dto::RenderState> _renderState = nullptr;

		std::unique_ptr<renderable::RenderableFactory> _renderableFactory = nullptr;
		dto::TextureDTO loadTextureFromResource(uint64_t id, const std::string& path);
	};
}
