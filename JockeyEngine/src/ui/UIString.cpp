//
// Created by rostikq on 8/5/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "UIString.h"

namespace JE {
    struct TextVertex {
        Vector2 Position;
        Vector2 UV;
    };

    void UIString::InitVAO() {
        glGenVertexArrays(1, &m_vao);
        glBindVertexArray(m_vao);

        glGenBuffers(1, &m_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TextVertex), 0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TextVertex), (void*)(offsetof(TextVertex, UV)));

        glBindVertexArray(0);
    }

    UIString::~UIString() {
        glDeleteVertexArrays(1, &m_vao);
        glDeleteBuffers(1, &m_vbo);
    }

    void UIString::UpdateVAO() {
        if (!m_font) return;
        if (m_text.empty()) {
            glBindVertexArray(m_vao);
            glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
            glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);
            glBindVertexArray(0);
            return;
        }

        m_vertexCount = 0;

        float xPos = 0.0f;
        float yPos = 0.0f;

        auto vertices = std::vector<TextVertex>();
        vertices.reserve(6 * m_text.size());
        auto& chars = m_font->GetBakedChars();
        const stbtt_bakedchar* rawChar = chars.data();
        for (char i : m_text) {
            if (i >= 32 && i <= 32 + 95) {
                stbtt_aligned_quad q;

                stbtt_GetBakedQuad(rawChar, 512, 512, i - 32, &xPos, &yPos, &q, 0);

                vertices.emplace_back(Vector2(q.x0, q.y1), Vector2(q.s0, q.t1)); //Top-left
                vertices.emplace_back(Vector2(q.x1, q.y1), Vector2(q.s1, q.t1)); //Top-right
                vertices.emplace_back(Vector2(q.x1, q.y0), Vector2(q.s1, q.t0)); //Down-right

                vertices.emplace_back(Vector2(q.x0, q.y1), Vector2(q.s0, q.t1)); //Top-left
                vertices.emplace_back(Vector2(q.x1, q.y0), Vector2(q.s1, q.t0)); //Down-right
                vertices.emplace_back(Vector2(q.x0, q.y0), Vector2(q.s0, q.t0)); //Down-left

                m_vertexCount += 6;
            }
        }
        m_boundingBox.x = xPos;
        m_boundingBox.y = yPos;

        glBindVertexArray(m_vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(TextVertex) * vertices.size(), vertices.data(), GL_DYNAMIC_DRAW);

        glBindVertexArray(0);
    }

    void UIString::Render(RenderContext &ctx) {
        if (!m_shader) return;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        m_shader->Use();
        m_shader->SetUniformMat4x4("uProjectionMtx", ctx.projectionMatrix);
        m_shader->SetUniformVec2("uPosition", m_position);
        m_shader->SetUniformFloat("uRotation", m_rotation);
        m_shader->SetUniformFloat("uScale", m_scale);
        m_shader->SetUniformVec4("uColor", m_color);
        m_shader->SetUniformVec2("uBoundingBox", m_boundingBox);
        m_shader->SetUniformInt("uHorizontalAlignment", m_horizontalAlignment);
        m_shader->SetUniformInt("uFontAtlas", 0);
        m_font->UseAtlas(0);

        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, m_vertexCount);
        glBindVertexArray(0);

        glDisable(GL_BLEND);
    }
} // JE