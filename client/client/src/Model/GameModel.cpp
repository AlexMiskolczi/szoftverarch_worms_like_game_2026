#include "Model/GameModel.h"

#include <qimage.h>

namespace client::model {
    GameModel::GameModel() {
        _renderableFactory = std::make_unique<renderable::RenderableFactory>();
    }

    void GameModel::setRenderState(std::shared_ptr<dto::RenderState> renderState) {
        _renderState = std::move(renderState);
    }


    std::vector<std::variant<dto::GeometryDTO, dto::TextureDTO> > GameModel::init() {
        //BackGround
        auto backgroundTexture = loadTextureFromResource(1,":/images/background.png");
        auto backgroundRenderable = _renderableFactory->makeTexturedSquare(1);

        _testing = {
            .geometryId = backgroundRenderable.geometryDTO.id,
            .textureId = backgroundTexture.id,
            .transform = glm::identity<glm::mat4>(),
        };

        //Worm
        auto wormTexture = loadTextureFromResource(2,":/images/worm.png");
        const uint32_t animationTileSize = 64;
        auto tileCountY = wormTexture.height / animationTileSize;
        auto tileCountX = wormTexture.width / animationTileSize;
        auto wormRenderable = _renderableFactory->makeTexturedTileAnimatedSquare(3, tileCountX, tileCountY);

        //Terrain
        auto terrainTexture = loadTextureFromResource(3,":/images/terain.png");
        auto terrainRenderable = _renderableFactory->makeTexturedSpline(
    3,
{
                { 0.0f,  4.0f },
                { 1.0f,  4.2f },
                { 2.0f,  4.8f },
                { 3.0f,  5.5f },
                { 4.0f,  5.8f },
                { 5.0f,  5.4f },
                { 6.0f,  4.6f },
                { 7.0f,  3.8f },
                { 8.0f,  3.5f },
                { 9.0f,  3.9f },
                {10.0f,  4.7f },
                {11.0f,  5.2f },
                {12.0f,  5.0f },
                {13.0f,  4.3f },
                {14.0f,  4.0f },
                {15.0f,  4.2f }
            },
            0.0f
        );


        return {
            backgroundTexture,
            backgroundRenderable.geometryDTO,
            terrainTexture,
            terrainRenderable.geometryDTO,
            wormTexture,
            wormRenderable.geometryDTO
        };
    }


    void GameModel::update() {
        //TODO: Update másik threden
        auto state = std::make_shared<dto::RenderStateDTO>();
        state->background = _testing;
        state->background.transform = glm::scale(glm::identity<glm::mat4>(), glm::vec3(10.0f, 10.0f, 1.0f));
        state->worldSizeX = 10;
        state->worldSizeY = 10;

        _renderState->store(
            std::move(state),
            std::memory_order::release
        );
    }


    dto::TextureDTO GameModel::loadTextureFromResource(uint64_t id, const std::string &path) {
        //TODO: DEBUG fgv, később törölni.
        QImage image(path.c_str());
        image = image.convertToFormat(QImage::Format_RGBA8888);
        image = image.flipped();

        dto::TextureDTO result;
        result.id = id;
        result.width = image.width();
        result.height = image.height();
        result.format = dto::TextureFormat::RGBA;

        const size_t rowBytes = static_cast<size_t>(result.width) * 4;
        result.data.resize(rowBytes * static_cast<size_t>(result.height));

        for (int y = 0; y < result.height; ++y) {
            std::memcpy(
                result.data.data() + y * rowBytes,
                image.constScanLine(y),
                rowBytes
            );
        }

        return result;
    }
}
