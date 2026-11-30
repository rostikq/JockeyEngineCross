//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "EntityHandle.h"

namespace JE {
    class IComponent {
    private:
        EntityHandle m_entityHandle;
    public:
        IComponent(EntityHandle entityHandle) : m_entityHandle(entityHandle) {}
        virtual ~IComponent() = default;

        virtual void Start() = 0;

        virtual void Update() = 0;

        virtual std::string GetName() const = 0;
    };
} // JE