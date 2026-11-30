//
// Created by rostikq on 7/5/2026.
//

#include "Texture.h"
#include <stb_image.h>

#include "core/Logger.h"

namespace JE {
    Texture::Texture(const uint32_t *bytesPtr, uint32_t width, uint32_t height, uint32_t format) {
        if (width <= 0 || height <= 0) {
            Logger::Error("[Texture] Invalid width or height.");
            return;
        }
        if (bytesPtr ==nullptr) {
            Logger::Error("[Texture] Invalid bytes pointer.");
            return;
        }

        int internalFormat = (format == GL_RGBA) ? GL_RGBA8 : GL_RGB8;

        glCreateTextures(GL_TEXTURE_2D,1, &m_id);

        glTextureStorage2D(m_id, 1, internalFormat, width, height);

        glTextureSubImage2D(m_id, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, bytesPtr);

        glGenerateTextureMipmap(m_id);

        Logger::Info("[Texture] Successfully generated texture " + std::to_string(m_id) + ".");
    }

    Texture::Texture(unsigned int id) {
        m_id = id;
    }

    Texture::~Texture() {
        glDeleteTextures(1, &m_id);
        Logger::Info("[Texture] Destroyed texture " + std::to_string(m_id) + ".");
    }

    std::shared_ptr<Texture> Texture::LoadFromFile(const char *filename, bool isFlipped, TextureType type) {
        stbi_set_flip_vertically_on_load(isFlipped);
        int width, height, channels;
        try {
            if (auto image = stbi_load(filename, &width, &height, &channels, 4)) {
                uint32_t format = (channels == 4) ? GL_RGBA : GL_RGB;
                auto texture = std::make_shared<Texture>((uint32_t*)image, width, height, GL_RGBA);

                stbi_image_free(image); // Free memory

                return texture;
            }
            throw std::runtime_error("Failed to load texture");
        }
        catch (std::exception &e) {
            Logger::Error("Error loading texture " + std::string(filename) + ".");
        }
        return nullptr;
    }

    std::shared_ptr<Texture> Texture::LoadCubemapFromFile(std::vector<std::string> directories, bool isFlipped) {
        stbi_set_flip_vertically_on_load(isFlipped);
        if (directories.empty() || directories.size() != 6) {
            Logger::Error("[Texture] Empty or wrong directories count.");
            return nullptr;
        }

        unsigned int id;

        glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &id);
        glBindTexture(GL_TEXTURE_CUBE_MAP, id);

        int width, height, channels;

        for (unsigned int i = 0; i < directories.size(); i++) {
            unsigned char* data = stbi_load(directories[i].c_str(), &width, &height, &channels, 3);
            if (data) {
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                         0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data
            );


                stbi_image_free(data);
            }
            else {
                Logger::Error("[Texture] Failed to load texture " + directories[i] + ".");
                stbi_image_free(data);
                return nullptr;
            }
        }

        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        std::shared_ptr<Texture> texture = std::make_shared<Texture>(id);
        return texture;
    }
}
