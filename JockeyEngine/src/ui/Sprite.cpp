//
// Created by rostikq on 7/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Sprite.h"

#include "glm/ext/matrix_transform.hpp"
#include "resource/DefaultModel.h"

namespace JE {
    Sprite::Sprite(EventManager &eventManager, const Vector2 position, Vector2 size, const std::shared_ptr<Texture> &texture):
    UIElement(eventManager, position), m_size(size), m_texture(texture) {
        m_vao = JE::Default::GetSpriteVAO();

        if (m_texture == nullptr) {
            m_texture = ResourceManager::GetInstance().GetResource<Texture>("t_placeholder_sprite");
        }

        m_shader = ResourceManager::GetInstance().GetResource<Shader>("default_sprite");
    }

    void Sprite::Render(RenderContext &ctx) {
        if (!m_shader) return;

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        ctx.modelMatrix = m_modelMatrix;
        if (m_texture)
        m_texture->Use();
        m_shader->Use();
        m_shader->SetUniformInt("uTexture", 0);
        m_shader->SetUniformMat4x4("uProjectionMtx", ctx.projectionMatrix);
        m_shader->SetUniformMat4x4("uViewMtx", ctx.viewMatrix);
        m_shader->SetUniformVec2("uPosition", m_position);
        m_shader->SetUniformVec2("uSize", m_size);
        m_shader->SetUniformFloat("uRotation", m_rotation);

        glBindVertexArray(m_vao);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        glDisable(GL_BLEND);
    }
} // JE