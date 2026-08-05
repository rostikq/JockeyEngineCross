#pragma once
#include "IResource.h"
#include <JEngineDLL.h>

#include "core/Logger.h"
//
// Created by rostikq on 7/5/2026.
//


namespace JE {
    class JE_API Texture final : public IResource {
    private:
        unsigned int m_id = 0;
    public:
        Texture(const uint32_t *bytesPtr, uint32_t width, uint32_t height, uint32_t format);

        ~Texture();

        static std::shared_ptr<Texture> LoadFromFile(const char *filename, bool isFlipped = true);

        void Use(unsigned int id = 0) {
            glActiveTexture(GL_TEXTURE0 + id);
            glBindTexture(GL_TEXTURE_2D, m_id);
        }
    };
}