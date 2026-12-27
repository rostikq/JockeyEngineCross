//
// Created by rostikq on 12/19/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "ecs/IComponent.h"

namespace JE {
    class JE_API IComponentStorage {
        public:
            virtual ~IComponentStorage() = default;

        virtual void DestroyComponent(EntityHandle handle) = 0;

        virtual IComponent* GetComponent(uint32_t index) = 0;
        virtual size_t GetComponentsSize() = 0;

        virtual void Update(double deltaTime) = 0;
    };
} // JE