//
// Created by rostikq on 12/29/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include "scene/Scene.h"
#include "scene/components/TransformComponent.h"
#include "scene/ecs/IComponent.h"

namespace JE {

    class PointLight : public IComponent {
    private:
        float m_intensity = 1;
        Vector3 m_color{1, 1, 1};
        float m_radius = 10;
    public:

        struct PointLightData {
            Vector4 positionAndDistance{0};
            Vector4 colorAndIntensity{1};
        };

        DEFINE_COMPONENT_NAME("PointLightComponent")

        PointLight(EntityHandle handle, Scene& world) : IComponent(handle, world) {

        };
        void SetIntensity(float intensity) { m_intensity = intensity; }
        void SetColor(Vector3 color) { m_color = color; }
        void SetRadius(float radius) { m_radius = radius; }

        float GetIntensity() const { return m_intensity; }
        Vector3 GetColor() const { return m_color; }
        float GetRadius() const { return m_radius; }

        PointLightData GetData() const {
            TransformComponent* transform = m_world.GetComponent<TransformComponent>(m_entityHandle);
            if (transform == nullptr) return {};
            Vector3 m_position = transform->GetPosition();
            return {
            .positionAndDistance = {m_position.x, m_position.y, m_position.z, m_radius},
            .colorAndIntensity = {m_color.x, m_color.y, m_color.z, m_intensity}
            };
        }
    };
} // JE