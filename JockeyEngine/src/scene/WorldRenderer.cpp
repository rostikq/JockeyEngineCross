//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "WorldRenderer.h"

#include "components/renderable/BillboardRenderComponent.h"

namespace JE {
    void WorldRenderer::Render() {
        auto m_cameraComponent = m_world.GetComponent<ProjectionCameraComponent>(m_camera);
        if (!m_cameraComponent) return;

        m_renderContext.projectionMatrix = m_cameraComponent->GetProjectionMatrix();
        m_renderContext.viewMatrix = m_cameraComponent->GetViewMatrix();
        m_renderContext.cameraUp = m_cameraComponent->GetUp();
        m_renderContext.cameraRight = m_cameraComponent->GetRight();

        glDisable(GL_CULL_FACE);
        glEnable(GL_DEPTH_TEST);
        try {
            if (m_world.GetComponentsView<BillboardRenderComponent>().empty()) return;
            for (RenderableComponent& component : m_world.GetComponentsView<BillboardRenderComponent>()) {
                auto* ptr = &component;


                component.Render(m_renderContext);
            }
        }
        catch (std::out_of_range& exception) {

        }
        glEnable(GL_CULL_FACE);
    }
} // JE