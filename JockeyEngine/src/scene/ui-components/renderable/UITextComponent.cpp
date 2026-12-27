//
// Created by rostikq on 12/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "UITextComponent.h"

#include <__msvc_ranges_to.hpp>

#include "resource/Mesh.h"

namespace JE {
    void UITextComponent::RecalculateVao() {
        if (!m_font) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UITextComponent] Font is not set!");
                alreadyWarned = true;
            }
        }
        if (m_text.empty()) return;
        if (m_vbo == 0) glGenBuffers(1, &m_vbo);
        if (m_vao == 0) glGenVertexArrays(1, &m_vao);
        glBindVertexArray(m_vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

        std::vector<TextVertex> vertices;
        vertices.reserve(m_text.size() * 6);

        stbtt_packedchar* packedCharArr = nullptr;


        float cursorX = 0, cursorY = 0;
        float boundsX = 0, boundsY = 0;
        for (int i = 0; i < m_text.size(); i++) {
            auto& c = m_text[i];

            char32_t cp = c;

            if (c >= 32 && c < 32 + 96) {
                packedCharArr = m_font->GetAsciiChars().data();
                cp = c - 32;
            }
            else if (c >= 0x0410 && c < 0x0410 + 146) {
                packedCharArr = m_font->GetCyrillicChars().data();
                cp = c - 0x0410;
            }
            else {
                continue;
            }

            stbtt_aligned_quad quad;

            stbtt_GetPackedQuad(packedCharArr, m_font->GetAtlasSize(), m_font->GetAtlasSize(), cp, &cursorX, &cursorY, &quad, true);

            vertices.push_back(TextVertex{
                quad.x0, quad.y0, quad.s0, quad.t0,
            });
            vertices.push_back(TextVertex{
                quad.x1, quad.y0, quad.s1, quad.t0,
            });
            vertices.push_back(TextVertex{
                quad.x0, quad.y1, quad.s0, quad.t1,
            });
            vertices.push_back(TextVertex{
                quad.x0, quad.y1, quad.s0, quad.t1,
            });
            vertices.push_back(TextVertex{
                quad.x1, quad.y0, quad.s1, quad.t0,
            });
            vertices.push_back(TextVertex{
                quad.x1, quad.y1, quad.s1, quad.t1,
            });

            boundsX = std::max(boundsX, quad.x1);
            boundsY = std::max(boundsY, quad.y1);
        }

        m_textBounds.x = boundsX;
        m_textBounds.y = boundsY;

        for (char32_t cp : m_text) {
            std::cout << std::hex << static_cast<int>(cp) << std::dec << std::endl;
        }

        m_verticesSize = vertices.size();

        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(TextVertex), vertices.data(), GL_STREAM_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TextVertex), nullptr);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TextVertex), (void*)(offsetof(TextVertex, u)));

        glBindVertexArray(0);
    }

    void UITextComponent::Render(RenderContext &context) {
        auto transform = m_world.GetComponent<UITransformComponent>(m_entityHandle);
        if (!transform) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UITextComponent] No UITransform set for UITextComponent");
                alreadyWarned = true;
            }
            return;
        }
        if (!m_shader) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UITextComponent] No shader set for UITextComponent");
                alreadyWarned = true;
            }
        }
        if (m_text.empty()) return;
        if (m_vbo == 0) RecalculateVao();
        if (m_font == nullptr) return;
        m_shader->Use();
        m_shader->SetUniformMat4x4("uProjectionMtx", context.projectionMatrix);
        m_shader->SetUniformVec2("uPosition", transform->GetPosition());
        m_shader->SetUniformVec2("uSize", transform->GetSize());
        m_shader->SetUniformInt("uVerticalAlignment", transform->GetVerticalAlignment());
        m_shader->SetUniformInt("uHorizontalAlignment", transform->GetHorizontalAlignment());
        m_shader->SetUniformVec2("uTextBounds", m_textBounds);
        m_shader->SetUniformInt("uZIndex", transform->GetZIndex());
        m_shader->SetUniformVec4("uColor", m_color);
        m_shader->SetUniformFloat("uRotation", transform->GetRotation());
        m_shader->SetUniformFloat("uScale", m_fontScale);
        m_shader->SetUniformInt("uTexture", 0);
        m_font->UseAtlas(0);
        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, m_verticesSize);
        glBindVertexArray(0);
    }
} // JE