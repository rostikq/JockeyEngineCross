//
// Created by rostikq on 7/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Canvas.h"

#include "core/Logger.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "world/IRenderable.h"

namespace JE {
    Canvas::Canvas(EventManager &eventManager, float width, float height) : m_eventManager(eventManager),
    m_width(width), m_height(height){
        Logger::Log("[Canvas] constructor");
        RecalculateProjection();
    }

    Canvas::~Canvas() {
        Logger::Log("[Canvas] destructor");
    }

    void Canvas::RecalculateProjection() {
        m_projection = glm::ortho(0.0f, m_width, 0.0f, m_height);
    }


    void Canvas::Render() {
        RenderContext ctx;
        ctx.projectionMatrix = m_projection;
        ctx.viewMatrix = glm::identity<Matrix4x4>();
        for (auto& e : m_elements) {
            if (auto ir = std::dynamic_pointer_cast<IRenderable>(e)) {
                ir->Render(ctx);
            }
        }
    }
} // JE