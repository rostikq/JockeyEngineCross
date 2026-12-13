//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "TransformComponent.h"

namespace JE {
    class Scene;
    class TransformSystem {
    private:
        Scene& m_world;
    public:
        TransformSystem(Scene& world) : m_world(world) {}

        ~TransformSystem() = default;

        void Update(double deltaTime);
    };
} // JE