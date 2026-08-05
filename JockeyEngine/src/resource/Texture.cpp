//
// Created by rostikq on 7/5/2026.
//

#include "Texture.h"
#include <stb_image.h>

#include "core/Logger.h"

namespace JE {
    Texture::Texture(const uint32_t *bytesPtr, uint32_t width, uint32_t height, uint32_t format) {
        if (width <= 0 || height <= 0) {
            Logger::Log("[Texture] Invalid width or height.");
            return;
        }
        if (bytesPtr ==nullptr) {
            Logger::Log("[Texture] Invalid bytes pointer.");
            return;
        }

        int internalFormat = (format == GL_RGBA) ? GL_RGBA8 : GL_RGB8;

        glCreateTextures(GL_TEXTURE_2D,1, &m_id);

        glTextureStorage2D(m_id, 1, internalFormat, width, height);

        glTextureSubImage2D(m_id, 0, 0, 0, width, height, format, GL_UNSIGNED_BYTE, bytesPtr);

        glGenerateTextureMipmap(m_id);

        Logger::Log("[Texture] Successfully generated texture " + std::to_string(m_id) + ".");
    }

    Texture::~Texture() {
        glDeleteTextures(1, &m_id);
        Logger::Log("[Texture] Destroyed texture " + std::to_string(m_id) + ".");
    }

    std::shared_ptr<Texture> Texture::LoadFromFile(const char *filename, bool isFlipped) {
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
            Logger::Log("Error loading texture " + std::string(filename) + ".");
        }
        return nullptr;
    }
}
