//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "UISpriteComponent.h"

namespace JE {
    void UISpriteComponent::Render(RenderContext &context) {
        auto transform = m_world.GetComponent<UITransformComponent>(m_entityHandle);
        if (!transform) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UISpriteComponent] No UITransform set for UISpriteComponent");
                alreadyWarned = true;
            }
            return;
        }

        if (!m_shader) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UISpriteComponent] No shader set for UISpriteComponent");
                alreadyWarned = true;
            }
        }
        if (!m_texture) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[UISpriteComponent] No texture set for UISpriteComponent");
                alreadyWarned = true;
            }
        }

        m_shader->Use();
        glBindVertexArray(m_vao);
        m_shader->SetUniformMat4x4("uProjectionMtx", context.projectionMatrix);
        m_shader->SetUniformMat4x4("uViewMtx", context.viewMatrix);
        m_shader->SetUniformInt("uVerticalAlignment", transform->GetVerticalAlignment());
        m_shader->SetUniformInt("uHorizontalAlignment", transform->GetHorizontalAlignment());
        m_shader->SetUniformInt("uZIndex", transform->GetZIndex());
        m_shader->SetUniformVec2("uPosition", transform->GetPosition());
        m_shader->SetUniformVec2("uSize", transform->GetSize());
        m_shader->SetUniformFloat("uRotation", transform->GetRotation());
        m_shader->SetUniformFloat("uTime", context.time);
        m_shader->SetUniformInt("uTexture", 0);
        m_texture->Use(0);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }
} // JE