//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include "World.h"
#include "components/renderable/RenderableComponent.h"
#include "components/renderer/ProjectionCameraComponent.h"
#include "core/RenderContext.h"

namespace JE {
    class JE_API WorldRenderer {
    private:
        World& m_world;
        std::weak_ptr<ProjectionCameraComponent> m_cameraComponent;

        RenderContext m_renderContext;

        bool m_cameraMissingWarned = false;
    public:
        WorldRenderer(World& world) : m_world(world), m_renderContext() {
            Logger::Info("WorldRenderer created");
        }

        ~WorldRenderer() = default;

        void SetCamera(const std::weak_ptr<ProjectionCameraComponent> &cameraComponent) {
            m_cameraComponent = cameraComponent;
        }

        void Update(double deltaTime) {
            m_renderContext.time += deltaTime;
        }

        void Render();
    };
} // JE