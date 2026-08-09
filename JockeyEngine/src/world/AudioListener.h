//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "Entity.h"
#include "core/EventManager.h"
#include "misc/Vector.h"
#include <JEngineDLL.h>

namespace JE {
    class JE_API AudioListener : public Entity {
    private:
        Vector2 m_rotationA;

        Vector3 m_forward;
        Vector3 m_up;

        void RecalculateDirectionVectors();
        void UpdateALTransform();
    public:
        AudioListener(World* world, const Vector3& position, const Vector2& rotation = Vector2(0,0))
            : Entity(position, world){
            m_position = position;
            m_rotationA = rotation;
            RecalculateDirectionVectors();
            UpdateALTransform();
        }
        ~AudioListener() = default;


        void SetPosition(Vector3 position) override { m_position = position; RecalculateDirectionVectors(); UpdateALTransform(); }
        void SetRotation(const Vector2& rotation) { m_rotationA = rotation; RecalculateDirectionVectors(); UpdateALTransform(); }
    };
} // JE