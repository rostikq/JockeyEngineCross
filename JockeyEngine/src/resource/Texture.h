#pragma once
#include "IResource.h"
#include <JEngineDLL.h>

#include "core/Logger.h"
//
// Created by rostikq on 7/5/2026.
//


namespace JE {

    enum class TextureType {
        GENERIC,
        CUBEMAP
    };

    class JE_API Texture final : public IResource {
    private:
        unsigned int m_id = 0;
    public:
        Texture(const uint32_t *bytesPtr, uint32_t width, uint32_t height, uint32_t format);
        Texture(unsigned int id);

        ~Texture();

        static std::shared_ptr<Texture> LoadFromFile(const char *filename, bool isFlipped = true, TextureType type = TextureType::CUBEMAP);

        static std::shared_ptr<Texture> LoadCubemapFromFile(
            std::vector<std::string> directories, bool isFlipped = true);

        void Use(unsigned int id = 0) {
            glActiveTexture(GL_TEXTURE0 + id);
            glBindTexture(GL_TEXTURE_2D, m_id);
        }

        unsigned int GetId() const { return m_id; }
    };
}