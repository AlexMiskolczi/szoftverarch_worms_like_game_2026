#include "Rendering/OpenGLRenderer.h"
#include <iostream>
#include <QFile>
#include <glm/gtc/type_ptr.hpp>
#include "DTO/RenderStateDTO.h"
#include "Rendering/Handles/GpuProgramHandle.h"
#include "Repositories/ThreadSafeDataRepository.h"

namespace client::rendering {
    void OpenGLRenderer::initialize() {
        initializeOpenGLFunctions();
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    void OpenGLRenderer::resize(int width, int height) {
        glViewport(0, 0, width, height);
    }

    void OpenGLRenderer::render(const std::shared_ptr<const dto::RenderStateDTO>& renderState) {
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //TODO:: Kamera osztály, mert a szerkesztőnél kell a kattintás helye is.
        auto& gpuProgramRepo = core::ThreadSafeRepository<GPUProgramIds, handles::GpuProgramHandle>::instance();
        auto& geometryRepo = core::ThreadSafeRepository<uint64_t, handles::GeometryHandle>::instance();
        auto& textureRepo = core::ThreadSafeRepository<uint64_t, handles::TextureHandle>::instance();

        if (renderState) {
            //Render Static entities
            auto program = gpuProgramRepo.get(GPUProgramIds::STATIC_TEXTURED);
            if (program) {
                glUseProgram(program->handle);
                uploadUniform(*program, "projection", renderState->projection);
                uploadUniform(*program, "view", renderState->view);
                //background
                auto texture = textureRepo.get(renderState->background.textureId);
                auto geometry = geometryRepo.get(renderState->background.geometryId);
                if (texture && geometry) {
                    uploadUniform(*program, "model", renderState->background.transform);
                    uploadUniform(*program, "colorTexture", *texture);
                    glBindVertexArray(geometry->vao);
                    glDrawElements(GL_TRIANGLES, geometry->indexCount, GL_UNSIGNED_INT, nullptr);
                    glBindVertexArray(0);
                }

                //map
                texture = textureRepo.get(renderState->map.textureId);
                geometry = geometryRepo.get(renderState->map.geometryId);
                if (texture && geometry) {
                    uploadUniform(*program, "model", renderState->map.transform);
                    uploadUniform(*program, "colorTexture", *texture);
                    glBindVertexArray(geometry->vao);
                    glDrawElements(GL_TRIANGLES, geometry->indexCount, GL_UNSIGNED_INT, nullptr);
                    glBindVertexArray(0);
                }


                //Normal Entities
                for (const auto& entity: renderState->entities) {
                    texture = textureRepo.get(entity.textureId);
                    geometry = geometryRepo.get(entity.geometryId);
                    if (texture && geometry) {
                        uploadUniform(*program, "model", entity.transform);
                        uploadUniform(*program, "colorTexture", *texture);
                        glBindVertexArray(geometry->vao);
                        glDrawElements(GL_TRIANGLES, geometry->indexCount, GL_UNSIGNED_INT, nullptr);
                        glBindVertexArray(0);
                    }
                }
            }

            //Animated Entites
            program = gpuProgramRepo.get(GPUProgramIds::ANIMATED_TEXTURED);
            if (program) {
                glUseProgram(program->handle);
                uploadUniform(*program, "projection", renderState->projection);
                uploadUniform(*program, "view", renderState->view);

                for (const auto& entity: renderState->animated) {
                    auto texture = textureRepo.get(entity.textureId);
                    auto geometry = geometryRepo.get(entity.geometryId);
                    if (texture && geometry) {
                        uploadUniform(*program, "offsetX", entity.animOffsetX);
                        uploadUniform(*program, "offsetY", entity.animOffsetY);
                        uploadUniform(*program, "spriteSize", entity.animSpriteSize);
                        uploadUniform(*program, "flipX", entity.facingRight);
                        uploadUniform(*program, "model", entity.transform);
                        uploadUniform(*program, "colorTexture", *texture);

                        glBindVertexArray(geometry->vao);
                        glDrawElements(GL_TRIANGLES, geometry->indexCount, GL_UNSIGNED_INT, nullptr);
                        glBindVertexArray(0);
                    }
                }
            }
        }
    }

    handles::TextureHandle OpenGLRenderer::loadTexture(const dto::TextureDTO& texture) {
        GLenum internalFormat;
        GLenum format;
        size_t channels;

        switch (texture.format) {
            case dto::TextureFormat::RGB:
                internalFormat = GL_RGB8;
                format = GL_RGB;
                channels = 3;
                break;

            case dto::TextureFormat::RGBA:
                internalFormat = GL_RGBA8;
                format = GL_RGBA;
                channels = 4;
                break;

            default:
                throw std::runtime_error("Unsupported texture format");
        }


        handles::TextureHandle handle;
        handle.width = texture.width;
        handle.height = texture.height;

        glGenTextures(1, &handle.handle);
        glBindTexture(GL_TEXTURE_2D, handle.handle);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexImage2D(GL_TEXTURE_2D,0, internalFormat, texture.width,texture.height,
            0,format,GL_UNSIGNED_BYTE, texture.data.data());

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        if (texture.repeat) {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        }
        else {
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        }

        glBindTexture(GL_TEXTURE_2D, 0);

        return handle;
    }


    handles::GeometryHandle OpenGLRenderer::loadGeometry(const dto::GeometryDTO& geometry) {
        handles::GeometryHandle handle;

        glGenVertexArrays(1, &handle.vao);
        glBindVertexArray(handle.vao);

        glGenBuffers(1, &handle.vertexBuffer);
        glBindBuffer(GL_ARRAY_BUFFER, handle.vertexBuffer);
        glBufferData(GL_ARRAY_BUFFER, geometry.vertexes.size() * sizeof(glm::vec2), geometry.vertexes.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), NULL);
        glEnableVertexAttribArray(0);

        glGenBuffers(1, &handle.uvBuffer);
        glBindBuffer(GL_ARRAY_BUFFER, handle.uvBuffer);
        glBufferData(GL_ARRAY_BUFFER, geometry.uvs.size() * sizeof(glm::vec2), geometry.uvs.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), NULL);
        glEnableVertexAttribArray(1);

        glGenBuffers(1, &handle.indexBuffer);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle.indexBuffer);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, geometry.indices.size() * sizeof(uint32_t), geometry.indices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        handle.vertexCount = geometry.vertexes.size();
        handle.indexCount = geometry.indices.size();

        return handle;
    }

    void OpenGLRenderer::destroyGeometry(const handles::GeometryHandle &geometry) {
        glDeleteBuffers(1, &geometry.vertexBuffer);
        glDeleteBuffers(1, &geometry.uvBuffer);
        glDeleteBuffers(1, &geometry.indexBuffer);
        glDeleteVertexArrays(1, &geometry.vao);
    }

    void OpenGLRenderer::destroyTexture(const handles::TextureHandle &texture) {
        glDeleteTextures(1, &texture.handle);
    }

    void OpenGLRenderer::deleteGpuPrograms() {
        auto& programRepository = core::ThreadSafeRepository<GPUProgramIds, handles::GpuProgramHandle>::instance();
        programRepository.forEach([&](const GPUProgramIds& id, const auto& handle) {
            glDeleteProgram(handle.handle);
        });
        programRepository.clear();
    }


    void OpenGLRenderer::createGpuPrograms() {
        loadGpuProgram(GPUProgramIds::STATIC_TEXTURED, ":/shaders/vertex.vert", ":/shaders/static_fragment.frag");
        loadGpuProgram(GPUProgramIds::ANIMATED_TEXTURED, ":/shaders/vertex.vert", ":/shaders/animated_fragment.frag");
    }

    void OpenGLRenderer::loadGpuProgram(GPUProgramIds id, const std::string &vertexShader, const std::string &fragmentShader) {

        handles::GpuProgramHandle handle;
        unsigned int vertexModule = 0;
        unsigned int fragmentModule = 0;

        try {
            handle.handle = glCreateProgram();
            if (handle.handle == 0) {
                throw std::runtime_error("Failed to create a new program");
            }

            vertexModule = loadShaderModule(loadShaderSource(vertexShader.c_str()), GL_VERTEX_SHADER);
            fragmentModule = loadShaderModule(loadShaderSource(fragmentShader.c_str()), GL_FRAGMENT_SHADER);

            glAttachShader(handle.handle, vertexModule);
            glAttachShader(handle.handle, fragmentModule);
            glLinkProgram(handle.handle);

            GLint success = GL_FALSE;
            glGetProgramiv(handle.handle, GL_LINK_STATUS, &success);

            if (success != GL_TRUE) {
                GLint length = 0;
                glGetProgramiv(handle.handle, GL_INFO_LOG_LENGTH, &length);

                std::string log(length > 0 ? length : 1, '\0');
                glGetProgramInfoLog(handle.handle, length, nullptr, log.data());

                throw std::runtime_error("Program linking failed: " + log);
            }

            glDetachShader(handle.handle, vertexModule);
            glDetachShader(handle.handle, fragmentModule);

            glDeleteShader(vertexModule);
            glDeleteShader(fragmentModule);

            auto& programRepository = core::ThreadSafeRepository<GPUProgramIds, handles::GpuProgramHandle>::instance();
            programRepository.insert(id, handle);

        } catch (...) {
            if (handle.handle != 0) {
                glDeleteProgram(handle.handle);
            }
            if (vertexModule != 0) {
                glDeleteShader(vertexModule);
            }
            if (fragmentModule != 0) {
                glDeleteShader(fragmentModule);
            }
            std::cerr << "Failed to create a new program!" << std::endl;
        }

    }

    std::string OpenGLRenderer::loadShaderSource(const QString& path) {
        QFile file(path);

        if (!file.open(QIODevice::ReadOnly)) {
            throw std::runtime_error(
                "Failed to open shader: " + path.toStdString()
            );
        }

        return file.readAll().toStdString();
    }

    unsigned int OpenGLRenderer::loadShaderModule(const std::string &shaderModuleCode, GLenum type) {
        GLuint shader = glCreateShader(type);

        const char* code = shaderModuleCode.c_str();
        glShaderSource(shader, 1, &code, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success != GL_TRUE) {
            GLint length = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

            std::string log(length > 0 ? length : 1, '\0');
            glGetShaderInfoLog(shader, length, nullptr, log.data());

            glDeleteShader(shader);
            throw std::runtime_error("Shader compilation failed: " + log);
        }

        return shader;
    }


    void OpenGLRenderer::uploadUniform(handles::GpuProgramHandle program, const std::string &uniform, const glm::mat4 &matrix) {
        GLint uniformLocation = glGetUniformLocation(program.handle, uniform.c_str());
        if (uniformLocation != -1) {
            glUniformMatrix4fv(uniformLocation, 1, GL_FALSE, glm::value_ptr(matrix));
        }
    }

    void OpenGLRenderer::uploadUniform(handles::GpuProgramHandle program, const std::string &uniform, const handles::TextureHandle &texture) {
        GLint uniformLocation = glGetUniformLocation(program.handle, uniform.c_str());
        if (uniformLocation != -1) {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture.handle);
            glUniform1i(uniformLocation, 0);
        }
    }

    void OpenGLRenderer::uploadUniform(handles::GpuProgramHandle program, const std::string &uniform, float f) {
        GLint uniformLocation = glGetUniformLocation(program.handle, uniform.c_str());
        if (uniformLocation != -1) {
            glUniform1f(uniformLocation, f);
        }
    }

    void OpenGLRenderer::uploadUniform(handles::GpuProgramHandle program, const std::string &uniform, const glm::vec2 &vec) {
        GLint uniformLocation = glGetUniformLocation(program.handle, uniform.c_str());
        if (uniformLocation != -1) {
            glUniform2fv(uniformLocation, 1, glm::value_ptr(vec));
        }
    }

    void OpenGLRenderer::uploadUniform(handles::GpuProgramHandle program, const std::string &uniform, uint32_t i) {
        GLint uniformLocation = glGetUniformLocation(program.handle, uniform.c_str());
        if (uniformLocation != -1) {
            glUniform1i(uniformLocation, i);
        }
    }

    void OpenGLRenderer::clearAssets() {
        auto& geometryRepository =
            core::ThreadSafeRepository<
                uint64_t,
                handles::GeometryHandle
            >::instance();

        auto& textureRepository =
            core::ThreadSafeRepository<
                uint64_t,
                handles::TextureHandle
            >::instance();

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);

        geometryRepository.forEach(
            [this](uint64_t id, const auto& geometry) {
                destroyGeometry(geometry);
            }
        );

        textureRepository.forEach(
            [this](uint64_t id, const auto& texture) {
                destroyTexture(texture);
            }
        );

        geometryRepository.clear();
        textureRepository.clear();
    }
}

