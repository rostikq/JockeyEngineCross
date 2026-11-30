//
// Created by rostikq on 7/16/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Font.h"
#include <fstream>

#include "Texture.h"
#include "core/Logger.h"

namespace JE {
    std::vector<unsigned char> Font::LoadFontIntoMemory(const std::string &fileDir) {
        std::ifstream fontFile(fileDir, std::ios::binary | std::ios::ate);

        if (!fontFile.is_open() && !fontFile.bad()) {
            Logger::Error("Failed to open font file: " + fileDir);
            return {};
        }

        std::streamsize size = fontFile.tellg();

        fontFile.seekg(0, std::ios::beg);
        std::vector<unsigned char> fontData(size);
        fontFile.read((char*)fontData.data(), size);

        Logger::Info(fileDir + " loaded with ", size, " bytes successfully");

        fontFile.close();

        return fontData;
    }

    void Font::BakeFont(const std::vector<unsigned char> &font ,std::vector<unsigned char> &bitmap) {
        stbtt_BakeFontBitmap(font.data(), 0, 32.0f, bitmap.data(), 512, 512, 32, 96, m_bakedchars.data());
    }

    void Font::CreateTexture(const std::vector<unsigned char>& bitmap) {
        glCreateTextures(GL_TEXTURE_2D ,1, &m_textureId);
        glTextureStorage2D(m_textureId, 1, GL_R8, 512, 512);
        glTextureSubImage2D(m_textureId, 0, 0, 0, 512, 512, GL_RED, GL_UNSIGNED_BYTE, bitmap.data());

        glTextureParameteri(m_textureId, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_textureId, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(m_textureId, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_textureId, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    Font::Font(const std::string &fileDir) {
        auto font = LoadFontIntoMemory(fileDir);

        if (font.empty()) {
            Logger::Error("Failed to load font file: " + fileDir);
            return;
        }

        std::vector<unsigned char> bitmap(512 * 512);

        BakeFont(font, bitmap);

        CreateTexture(bitmap);

        Logger::Info("Successfully loaded " + fileDir + " font");
    }

    Font::~Font() {
        glDeleteTextures(1, &m_textureId);
    }
}// JE