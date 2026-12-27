//
// Created by rostikq on 7/16/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <array>
#include <stb_truetype.h>
#include <string>
#include <vector>
#include <JEngineDLL.h>

#include "IResource.h"

namespace JE {
    class JE_API Font : public IResource {
    private:
        bool m_isInitialized = false;
        std::array<stbtt_bakedchar, 96> m_bakedchars;

        std::array<stbtt_packedchar, 96> m_asciiChars{};
        std::array<stbtt_packedchar, 146> m_cyrillicChars{};

        unsigned int m_textureId = 0;

        int m_atlasSize;

        std::vector<unsigned char> LoadFontIntoMemory(const std::string &fileDir);
        void BakeFont(const std::vector<unsigned char> &font, std::vector<unsigned char> &bitmap);
        void PackFont(const std::vector<unsigned char> &font,
            std::vector<unsigned char> &bitmap,
            int atlasSize, float fontSize);
        void CreateTexture(const std::vector<unsigned char>& bitmap, int atlasSize);
    public:
        Font(const std::string& fileDir, float fontSize = 32.0f, int atlasSize = 1024);
        ~Font();

        void UseAtlas(unsigned int slot = 0) {
            glActiveTexture(GL_TEXTURE0 + slot);
            glBindTexture(GL_TEXTURE_2D, m_textureId);
        }

        std::array<stbtt_packedchar, 96>& GetAsciiChars() { return m_asciiChars; }
        std::array<stbtt_packedchar, 146>& GetCyrillicChars() { return m_cyrillicChars; }

        std::array<stbtt_bakedchar, 96>& GetBakedChars(){ return m_bakedchars; };

        int GetAtlasSize() { return m_atlasSize; }
    };
} // JE