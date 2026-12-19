//
// Created by rostikq on 12/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include "scene/ecs/IComponent.h"

namespace JE {
    class UITransformComponent : public IComponent {
    private:
        Vector2 m_position{0};
        Vector2 m_size{1};
        float m_rotation = 0;

        int m_verticalAlignment = 0;
        int m_horizontalAlignment = 0;

        int m_zIndex = 0;
    public:
        static constexpr const char* NAME = "UITransformComponent";
        std::string GetName() const override { return NAME; }

        UITransformComponent(EntityHandle handle, Scene& world) : IComponent(handle, world) {
        }


        Vector2 GetPosition() const { return m_position; }
        Vector2 GetSize() const { return m_size; }
        float GetRotation() const { return m_rotation; }
        int GetZIndex() const { return m_zIndex; }
        int GetVerticalAlignment() const { return m_verticalAlignment; }
        int GetHorizontalAlignment() const { return m_horizontalAlignment; }

        void SetPosition(Vector2 position) { m_position = position; }
        void SetSize(Vector2 size) { m_size = size; }
        void SetRotation(float rotation) { m_rotation = rotation; }
        void SetZIndex(int zIndex) { m_zIndex = zIndex; }
        void SetVerticalAlignment(int alignment) { m_verticalAlignment = alignment; }
        void SetHorizontalAlignment(int alignment) { m_horizontalAlignment = alignment; }
    };
} // JE