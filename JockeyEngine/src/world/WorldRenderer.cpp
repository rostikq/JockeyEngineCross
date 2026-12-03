//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "WorldRenderer.h"

namespace JE {
    void WorldRenderer::Render() {
        if (m_cameraComponent.expired()) {
            if (!m_cameraMissingWarned) {
                Logger::Warn("[WorldRenderer] No camera component set for WorldRenderer");
                m_cameraMissingWarned = true;
            }
            return;
        }
        m_renderContext.projectionMatrix = m_cameraComponent.lock()->GetProjectionMatrix();
        m_renderContext.viewMatrix = m_cameraComponent.lock()->GetViewMatrix();
        m_renderContext.cameraUp = m_cameraComponent.lock()->GetUp();
        m_renderContext.cameraRight = m_cameraComponent.lock()->GetRight();

        glDisable(GL_CULL_FACE);

        try {
            for (auto& component : m_world.GetComponentMap().at(RenderableComponent::NAME)) {
                if (!component) continue;
                std::shared_ptr<RenderableComponent> renderableComponent = std::static_pointer_cast<RenderableComponent>(component);
                renderableComponent->Render(m_renderContext);
            }
        }
        catch (std::out_of_range& exception) {
            Logger::Warn("[WorldRenderer] No RenderableComponent found in the world. Implicitly creating vector");
            m_world.GetComponentMap()[RenderableComponent::NAME] = std::vector<std::shared_ptr<IComponent>>();
        }
    }
} // JE