//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "Scene.h"
#include "core/RenderContext.h"

namespace JE {
    class JE_API UIRenderer {
    private:
        Scene& m_uiScene;

        RenderContext m_renderContext;
        Vector2 m_canvasSize;

        Matrix4x4 m_projectionMatrix;

        void RecalculateProjectionMatrix();
    public:
        UIRenderer(Scene& uiScene, Vector2 canvasSize) : m_uiScene(uiScene), m_renderContext() {
            Logger::Info("UIRenderer created");
            m_canvasSize = canvasSize;
            RecalculateProjectionMatrix();
        }
        ~UIRenderer() = default;

        void Update(double deltaTime) {
            m_renderContext.time += deltaTime;
        }

        void Render();
    };
} // JE