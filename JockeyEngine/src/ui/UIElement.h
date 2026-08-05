//
// Created by rostikq on 7/17/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <JEngineDLL.h>

#include "core/EventManager.h"
#include "misc/Vector.h"

namespace JE {
    class JE_API UIElement {
    protected:
        Vector2 m_position;
        float m_rotation = 0;

        EventManager& m_eventManager;

    public:
        virtual ~UIElement() = default;

        UIElement(EventManager& eventManager, const Vector2 position) :
        m_eventManager(eventManager) {
            m_position = position;
        }

        UIElement(EventManager& eventManager) : UIElement(eventManager,Vector2(0,0)) {};

        virtual void SetPosition(Vector2 position) {
            m_position = position;
        }

        virtual void SetRotation(float rotation) {
            m_rotation = rotation;
        }

        Vector2 GetPosition() const { return m_position; }

        float GetRotation() const { return m_rotation; }
    };
} // JE