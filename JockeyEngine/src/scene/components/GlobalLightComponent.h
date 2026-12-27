//
// Created by rostikq on 12/28/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include "scene/ecs/IComponent.h"

namespace JE {
    class JE_API GlobalLightComponent : public IComponent {
    private:
        Vector3 m_color{1, 1, 1};
        float m_intensity = 1;
        Vector3 m_direction{-0.5f, -1.0f, -0.3f};
        Vector3 m_ambientColor{0.3843, 0.4118, 0.5961};
    public:
        DEFINE_COMPONENT_NAME("GlobalLightComponent");

        GlobalLightComponent(EntityHandle handle, Scene& world) : IComponent(handle, world) {}

        void SetColor(Vector3 color) { m_color = color; }
        void SetIntensity(float intensity) { m_intensity = intensity; }
        void SetDirection(Vector3 direction) { m_direction = direction; }
        void SetAmbientColor(Vector3 ambientColor) { m_ambientColor = ambientColor; }

        Vector3 GetColor() const { return m_color; }
        float GetIntensity() const { return m_intensity; }
        Vector3 GetDirection() const { return m_direction; }
        Vector3 GetAmbientColor() const { return m_ambientColor; }
    };

} // JE