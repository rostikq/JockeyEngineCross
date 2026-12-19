//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Scene.h"

#include "ecs/IComponent.h"

namespace JE {
    EntityHandle Scene::CreateEntity() {
        EntityHandle handle = EntityHandle(m_entityCurrId++);
        m_entities.push_back(handle);
        return handle;
    }

    void Scene::RemoveEntity(EntityHandle handle) {
        for (auto& componentVec : m_components) {
            componentVec.second->DestroyComponent(handle);
        }
        std::erase(m_entities, handle);
    }

    void Scene::Update(double deltaTime) {
        m_eventManager.DispatchAllEvents();
        for (auto& componentVec : m_components) {
            auto size = componentVec.second->GetComponentsSize();
            for (int i = 0; i < size; i++) {
                auto component = componentVec.second->GetComponent(i);
                if (!component->IsStarted()) component->Start();
                component->Update(deltaTime);
            }
        }
    }
} // JE
