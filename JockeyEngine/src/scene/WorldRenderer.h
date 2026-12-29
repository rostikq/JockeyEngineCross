//
// Created by rostikq on 12/3/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include "Scene.h"
#include "components/renderable/RenderableComponent.h"
#include "components/renderer/ProjectionCameraComponent.h"
#include <vector>
#include "core/RenderContext.h"
#include "events/TransformMatrixChangeEvent.h"

namespace JE {
    class JE_API WorldRenderer : public IListener {
    private:
        Scene& m_world;
        EntityHandle m_camera = EntityHandle::Null();

        RenderContext m_renderContext;

        bool m_cameraMissingWarned = false;


        std::vector<PointLight::PointLightData> m_importantLights;

        void RecollectImportantLights();
    public:
        WorldRenderer(Scene& world) : m_world(world), m_renderContext() {
            Logger::Info("WorldRenderer created");
        }

        ~WorldRenderer() {

        }

        void SetCamera(const EntityHandle handle) {
            m_camera = handle;
        }

        void Update(double deltaTime) {
            m_renderContext.time += deltaTime;
        }

        void Render();

        void OnEvent(const Event &event) override {
            if (event.GetType() == EventType::TRANSFORM_MATRIX_CHANGE_EVENT) {
                auto* transformEvent = static_cast<const TransformMatrixChangeEvent*>(&event);
                if (transformEvent->author == m_camera) {
                    RecollectImportantLights();
                }
            }
        }
    };
} // JE