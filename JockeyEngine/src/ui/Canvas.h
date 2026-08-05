//
// Created by rostikq on 7/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include "UIElement.h"
#include "core/EventManager.h"

namespace JE {
    class JE_API Canvas {
    private:
        std::vector<std::shared_ptr<UIElement>> m_elements;

        EventManager& m_eventManager;

        float m_width;
        float m_height;

        Matrix4x4 m_projection;

        void RecalculateProjection();
    public:
        Canvas(EventManager& eventManager, float width = 640, float height = 480);
        ~Canvas();

        void SetViewportSize(float width, float height) {
            m_width = width; m_height = height;
            RecalculateProjection();
        }
        void SetViewportWidth(float width) {
            m_width = width;
            RecalculateProjection();
        }
        void SetViewportHeight(float height) {
            m_height = height;
            RecalculateProjection();
        }

        void AddElement(std::shared_ptr<UIElement> element) {
            m_elements.push_back(element);
        }

        void Update(double deltaTime);
        void Render();
    };
} // JE