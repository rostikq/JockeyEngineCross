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

        unsigned int m_textureId = 0;

        std::vector<unsigned char> LoadFontIntoMemory(const std::string &fileDir);
        void BakeFont(const std::vector<unsigned char> &font, std::vector<unsigned char> &bitmap);
        void CreateTexture(const std::vector<unsigned char>& bitmap);
    public:
        Font(const std::string& fileDir);
        ~Font();

        void UseAtlas(unsigned int slot = 0) {
            glActiveTexture(GL_TEXTURE0 + slot);
            glBindTexture(GL_TEXTURE_2D, m_textureId);
        }

        std::array<stbtt_bakedchar, 96>& GetBakedChars(){ return m_bakedchars; };
    };
} // JE