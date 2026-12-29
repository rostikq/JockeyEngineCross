//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "BillboardRenderComponent.h"

namespace JE {
    void BillboardRenderComponent::Render(RenderContext &context) {
        auto m_transform = m_world.GetComponent<TransformComponent>(m_entityHandle);
        if (!m_transform) return;

        if (!m_shader) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[BillboardRenderComponent] No shader set for BillboardRenderComponent");
                alreadyWarned = true;
            }
            return;
        }
        if (!m_texture) {
            static bool alreadyWarned = false;
            if (!alreadyWarned) {
                Logger::Warn("[BillboardRenderComponent] No texture set for BillboardRenderComponent");
                alreadyWarned = true;
            }
            return;
        }

        glBindVertexArray(m_vao);

        m_shader->Use();
        m_shader->SetUniformMat4x4("uProjectionMtx", context.projectionMatrix);
        m_shader->SetUniformMat4x4("uViewMtx", context.viewMatrix);
        m_shader->SetUniformVec3("uCenterPosition", m_transform->GetPosition());
        m_shader->SetUniformVec2("uBillboardScale", m_scale);
        m_shader->SetUniformVec3("uCameraRight", context.cameraRight);
        m_shader->SetUniformVec3("uCameraUp", context.cameraUp);
        m_shader->SetUniformFloat("uTime", context.time);
        m_shader->SetUniformVec3("uGlobalLightDirection", context.globalLightDirection);
        m_shader->SetUniformVec3("uGlobalLightColor", context.globalLightColor);
        m_shader->SetUniformFloat("uGlobalLightIntensity", context.globalLightIntensity);
        m_shader->SetUniformVec3("uAmbientColor", context.ambientColor);

        for (int i = 0; i < 8; i++) {
            m_shader->SetUniformVec4("uPointLights[" + std::to_string(i) + "].positionAndDistance",
                context.pointLightData[i].positionAndDistance);
            m_shader->SetUniformVec4("uPointLights[" + std::to_string(i) + "].colorAndIntensity",
                context.pointLightData[i].colorAndIntensity);
        }

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_texture->GetId());

        m_shader->SetUniformInt("uTexture", 0);
        m_texture->Use(0);

        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }
}
