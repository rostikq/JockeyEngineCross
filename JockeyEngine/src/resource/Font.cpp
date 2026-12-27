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

    void Font::PackFont(const std::vector<unsigned char> &font,
        std::vector<unsigned char> &bitmap,
        int atlasSize,
        float fontSize) {
        stbtt_pack_context ctx;
        stbtt_PackBegin(&ctx, bitmap.data(),
            atlasSize,
            atlasSize, 0, 1,
            nullptr);


        stbtt_pack_range ranges[2] = {

        };

        ranges[0].font_size = fontSize;
        ranges[0].first_unicode_codepoint_in_range = 32;
        ranges[0].num_chars = 96;
        ranges[0].chardata_for_range = m_asciiChars.data();
        ranges[1].font_size = fontSize;
        ranges[1].first_unicode_codepoint_in_range = 0x0410;
        ranges[1].num_chars = 146;
        ranges[1].chardata_for_range = m_cyrillicChars.data();

        int ok = stbtt_PackFontRanges(&ctx, font.data(), 0, ranges, 2);
        stbtt_PackEnd(&ctx);
        Logger::Info("PackFontRanges result: ", ok);
    }

    void Font::CreateTexture(const std::vector<unsigned char>& bitmap, int atlasSize) {
        glCreateTextures(GL_TEXTURE_2D ,1, &m_textureId);
        glTextureStorage2D(m_textureId, 1, GL_R8, atlasSize, atlasSize);
        glTextureSubImage2D(m_textureId, 0, 0, 0, atlasSize, atlasSize, GL_RED, GL_UNSIGNED_BYTE, bitmap.data());

        glTextureParameteri(m_textureId, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_textureId, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTextureParameteri(m_textureId, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTextureParameteri(m_textureId, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    Font::Font(const std::string &fileDir, float fontSize, int atlasSize) {
        auto font = LoadFontIntoMemory(fileDir);
        m_atlasSize = atlasSize;

        if (font.empty()) {
            Logger::Error("Failed to load font file: " + fileDir);
            return;
        }

        std::vector<unsigned char> bitmap(atlasSize * atlasSize);

        PackFont(font, bitmap, atlasSize, fontSize);

        CreateTexture(bitmap, atlasSize);

        Logger::Info("Successfully loaded " + fileDir + " font");
    }

    Font::~Font() {
        glDeleteTextures(1, &m_textureId);
    }
}// JE