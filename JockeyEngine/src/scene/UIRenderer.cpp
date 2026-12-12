//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "UIRenderer.h"

#include "components/renderable/RenderableComponent.h"

namespace JE {
    void UIRenderer::RecalculateProjectionMatrix() {
        m_projectionMatrix = glm::ortho(
            0.0f, m_canvasSize.x,
            m_canvasSize.y, 0.0f,
            -100.0f, 100.0f);
    }

    void UIRenderer::Render() {
        try {


            auto& renderVec = m_uiScene.GetComponentMap().at("RenderableComponent");

            m_renderContext.projectionMatrix = m_projectionMatrix;

            m_renderContext.viewMatrix = glm::mat4(1.0f);

            glDisable(GL_CULL_FACE);
            glDisable(GL_DEPTH_TEST);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glDisable(GL_CULL_FACE);

            for (auto& component : renderVec) {
                if (component)
                    std::static_pointer_cast<RenderableComponent>(component)->Render(m_renderContext);
            }
            glEnable(GL_CULL_FACE);
            glEnable(GL_DEPTH_TEST);
        }
        catch (std::out_of_range) {
            Logger::Warn("[UIRenderer] No RenderableComponent found in the scene. Creating vector...");
            m_uiScene.GetComponentMap()["RenderableComponent"] = std::vector<std::shared_ptr<IComponent>>();
        }
    }
} // JE