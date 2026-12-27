//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "WorldRenderer.h"

#include "components/GlobalLightComponent.h"
#include "components/renderable/BillboardRenderComponent.h"
#include "components/renderable/ModelRenderComponent.h"

namespace JE {
    void WorldRenderer::Render() {
        auto m_cameraComponent = m_world.GetComponent<ProjectionCameraComponent>(m_camera);
        if (!m_cameraComponent) return;

        m_renderContext.projectionMatrix = m_cameraComponent->GetProjectionMatrix();
        m_renderContext.viewMatrix = m_cameraComponent->GetViewMatrix();
        m_renderContext.cameraUp = m_cameraComponent->GetUp();
        m_renderContext.cameraRight = m_cameraComponent->GetRight();

        glEnable(GL_DEPTH_TEST);
        try {
            if (!m_world.GetComponentsView<GlobalLightComponent>().empty()) {
                GlobalLightComponent& light = m_world.GetComponentsView<GlobalLightComponent>().front();
                m_renderContext.globalLightIntensity = light.GetIntensity();
                m_renderContext.globalLightDirection = light.GetDirection();
                m_renderContext.globalLightColor = light.GetColor();
                m_renderContext.ambientColor = light.GetAmbientColor();
            }

            if (!m_world.GetComponentsView<BillboardRenderComponent>().empty()) {
                for (RenderableComponent& component : m_world.GetComponentsView<BillboardRenderComponent>()) {
                    glDisable(GL_CULL_FACE);
                    component.Render(m_renderContext);
                    glEnable(GL_CULL_FACE);
                }
            }
            if (!m_world.GetComponentsView<ModelRenderComponent>().empty()) {
                for (RenderableComponent& component : m_world.GetComponentsView<ModelRenderComponent>()) {
                    component.Render(m_renderContext);
                }
            }
        }
        catch (std::out_of_range& exception) {

        }
    }
} // JE