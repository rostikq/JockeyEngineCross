//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TransformSystem.h"

#include "world/World.h"

namespace JE {
    void TransformSystem::Update(double deltaTime) {
        try {
            for (auto& component : m_world.GetComponentMap().at("TransformComponent")) {
                if (component)
                    std::static_pointer_cast<TransformComponent>(component)->UpdateWorldMatrix();
            }
        }
        catch (std::out_of_range) {
            Logger::Warn("[TransformSystem] No TransformComponent found in the world. Creating vector...");
            m_world.GetComponentMap()["TransformComponent"] = std::vector<std::shared_ptr<IComponent>>();
        }
    }
} // JE