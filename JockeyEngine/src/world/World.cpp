//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "World.h"

#include "ecs/IComponent.h"

namespace JE {
    EntityHandle World::CreateEntity() {
        EntityHandle handle = EntityHandle(m_entityCurrId++);
        m_entities.push_back(handle);
        return handle;
    }

    void World::RemoveEntity(EntityHandle handle) {
        for (auto& componentVec : m_components) {
            if (componentVec.second.size() > handle.GetId()) {
                componentVec.second.at(handle.GetId()) = nullptr;
            }
        }
        std::erase(m_entities, handle);
    }

    void World::Update(double deltaTime) {
        m_transformSystem.Update(deltaTime);
        m_eventManager.DispatchAllEvents();
        for (auto& componentVec : m_components) {
            for (const auto& component : componentVec.second) {
                if (!component) continue;
                if (!component->IsStarted())
                    component->Start();
                component->Update(deltaTime);
            }
        }
    }
} // JE
