//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <string>

#include <JEngineDLL.h>
#include "EntityHandle.h"
#include "world/World.h"

namespace JE {
    class JE_API IComponent {
    private:
        bool m_isStarted = false;
    protected:
        EntityHandle m_entityHandle;

        World& m_world;


    public:
        IComponent(EntityHandle handle, World& world) : m_entityHandle(handle), m_world(world) {

        }

        virtual ~IComponent() = default;

        virtual void Awake() {}
        virtual void Start() {
            m_isStarted = true;
        }
        virtual void Update(double deltaTime) {}
        virtual void Render() {}

        bool IsStarted() const { return m_isStarted; }

        EntityHandle GetEntityHandle() const { return m_entityHandle; }

        virtual std::string GetName() const = 0;
    };
} // JE