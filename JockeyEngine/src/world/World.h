//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation
// All rights reserved
//

#pragma once
#include "ecs/EntityHandle.h"
#include "ecs/IComponent.h"

namespace JE {
    class World {
    private:
        std::vector<EntityHandle> m_entities;
        std::unordered_map<std::string, std::vector<IComponent>> m_components;
    public:
        World(unsigned int startEntityPoolSize);
        ~World() = default;


    };
}
