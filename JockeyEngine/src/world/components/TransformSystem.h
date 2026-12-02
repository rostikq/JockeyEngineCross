//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "TransformComponent.h"

namespace JE {
    class World;
    class TransformSystem {
    private:
        World& m_world;
    public:
        TransformSystem(World& world) : m_world(world) {}

        ~TransformSystem() = default;

        void Update(double deltaTime);
    };
} // JE