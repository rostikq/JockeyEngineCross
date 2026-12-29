//
// Created by rostikq on 12/20/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "ModelRenderComponent.h"

#include "scene/Scene.h"
#include "scene/components/TransformComponent.h"

namespace JE {
    void ModelRenderComponent::Render(RenderContext &ctx) {
        auto transform = m_world.GetComponent<TransformComponent>(m_entityHandle);
        if (!transform) return;
        if (!m_model) return;
        if (!m_shader) return;

        ctx.modelMatrix = transform->GetWorldMatrix();

        m_shader->Use();
        m_shader->SetUniformInt("uTexture", 0);
        m_shader->SetUniformInt("uNormalMap", 1);
        m_shader->SetUniformInt("uShadowMap", 16);
        m_shader->SetUniformInt("uCubemap", 3);

        m_shader->SetUniformFloat("uTime", ctx.time);

        m_shader->SetUniformMat4x4("uProjectionMtx", ctx.projectionMatrix);
        m_shader->SetUniformMat4x4("uViewMtx", ctx.viewMatrix);
        m_shader->SetUniformMat4x4("uModelMtx", ctx.modelMatrix);
        m_shader->SetUniformMat4x4("uLightSpaceMtx", ctx.lightMatrix);
        m_shader->SetUniformVec3("uGlobalLightDirection", ctx.globalLightDirection);
        m_shader->SetUniformVec3("uGlobalLightColor", ctx.globalLightColor);
        m_shader->SetUniformFloat("uGlobalLightIntensity", ctx.globalLightIntensity);
        m_shader->SetUniformVec3("uAmbientColor", ctx.ambientColor);

        for (int i = 0; i < 8; i++) {
            m_shader->SetUniformVec4("uPointLights[" + std::to_string(i) + "].positionAndDistance",
                ctx.pointLightData[i].positionAndDistance);
            m_shader->SetUniformVec4("uPointLights[" + std::to_string(i) + "].colorAndIntensity",
                ctx.pointLightData[i].colorAndIntensity);
        }

        m_shader->SetUniformVec3("uCameraPosition", ctx.cameraPosition);

        glActiveTexture(GL_TEXTURE16);
        glBindTexture(GL_TEXTURE_2D, ctx.shadowmapId);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_CUBE_MAP, ctx.cubemapId);
        ctx.shader = m_shader;
        m_shader->Use();
        m_shader->SetUniformVec3("uModelColor", m_color);
        m_model->Render(ctx);
    }
}
