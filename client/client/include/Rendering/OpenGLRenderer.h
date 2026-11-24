#pragma once

#include <QOpenGLFunctions_3_3_Core>

#include "DTO/GeometryDTO.h"
#include "DTO/RenderStateDTO.h"
#include "DTO/TextureDTO.h"
#include "Handles/GeometryHandle.h"
#include "Handles/GpuProgramHandle.h"
#include "Handles/TextureHandle.h"

namespace client::rendering {

    enum class GPUProgramIds : uint32_t {
        STATIC_TEXTURED = 1,
        ANIMATED_TEXTURED = 2,
    };



    class OpenGLRenderer: protected QOpenGLFunctions_3_3_Core {

    public:
        void initialize();
        void resize(int width, int height);
        void render(const std::shared_ptr<const dto::RenderStateDTO>& renderState);

        handles::TextureHandle loadTexture(const dto::TextureDTO& texture);
        handles::GeometryHandle loadGeometry(const dto::GeometryDTO& geometry);

        void destroyTexture(const handles::TextureHandle& texture);
        void destroyGeometry(const handles::GeometryHandle& geometry);

        void deleteGpuPrograms();
        void createGpuPrograms();

        void uploadUniform(handles::GpuProgramHandle program, const std::string& uniform, const glm::mat4& matrix);
        void uploadUniform(handles::GpuProgramHandle program, const std::string& uniform, float f);
        void uploadUniform(handles::GpuProgramHandle program, const std::string& uniform, const glm::vec2& vec);
        void uploadUniform(handles::GpuProgramHandle program, const std::string& uniform, const handles::TextureHandle& texture);
        void uploadUniform(handles::GpuProgramHandle program, const std::string& uniform, uint32_t i);

        void clearAssets();
    private:
        void loadGpuProgram(GPUProgramIds id, const std::string& vertexShader, const std::string& fragmentShader);
        static std::string loadShaderSource(const QString& path);
        unsigned int loadShaderModule(const std::string& shaderModuleCode, GLenum type);

    };
}

