//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "UIRenderer.h"

#include "components/renderable/RenderableComponent.h"
#include "ui-components/renderable/UISpriteComponent.h"
#include "ui-components/renderable/UITextComponent.h"

namespace JE {
    void UIRenderer::RecalculateProjectionMatrix() {
        m_projectionMatrix = glm::ortho(
            0.0f, m_canvasSize.x,
            m_canvasSize.y, 0.0f,
            -100.0f, 100.0f);
    }

    void UIRenderer::Render() {
        try {


            m_renderContext.projectionMatrix = m_projectionMatrix;

            m_renderContext.viewMatrix = glm::mat4(1.0f);

            glDisable(GL_CULL_FACE);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glDisable(GL_CULL_FACE);

            for (auto& component : m_uiScene.GetComponentsView<UITextComponent>()) {
                    component.Render(m_renderContext);
            }
            for (auto& component : m_uiScene.GetComponentsView<UISpriteComponent>()) {
                component.Render(m_renderContext);
            }
            glEnable(GL_CULL_FACE);
        }
        catch (std::out_of_range) {
            Logger::Warn("[UIRenderer] No RenderableComponent found in the scene. Creating vector...");
        }
    }
} // JE