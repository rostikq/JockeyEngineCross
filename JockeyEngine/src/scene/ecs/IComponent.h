//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <string>

#include <JEngineDLL.h>
#include "EntityHandle.h"

#define DEFINE_COMPONENT_NAME(name) \
    static constexpr const char* NAME = name; \
    std::string GetName() const override { return NAME; }

namespace JE {
    class Scene;

    class JE_API IComponent {
    private:
        bool m_isStarted = false;
    protected:
        EntityHandle m_entityHandle;

        Scene& m_world;


    public:
        IComponent(EntityHandle handle, Scene& world) : m_entityHandle(handle), m_world(world) {

        }

        IComponent(IComponent&& other) noexcept
            : m_entityHandle(other.m_entityHandle), m_world(other.m_world) {
        }

        IComponent(const IComponent&) = delete;
        IComponent& operator=(const IComponent&) = delete;
        IComponent& operator=(IComponent&&) = delete;

        virtual ~IComponent() = default;

        virtual void Awake() {}
        virtual void Start() {
            m_isStarted = true;
        }
        virtual void Update(double deltaTime) {}

        bool IsStarted() const { return m_isStarted; }

        EntityHandle GetEntityHandle() const { return m_entityHandle; }

        virtual std::string GetName() const = 0;
    };
} // JE