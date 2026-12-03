//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>
#include <map>

#include "core/Logger.h"
#include "ecs/EntityHandle.h"

#include "components/TransformSystem.h"
#include "core/EventManager.h"

namespace JE {
    class IComponent;

    class JE_API World {
    private:

        int m_entityCurrId = 0;
        std::vector<EntityHandle> m_entities;

        std::map<std::string, std::vector<std::shared_ptr<IComponent> > > m_components;

        EventManager m_eventManager;

        TransformSystem m_transformSystem;

        bool m_isInitialized = false;
    public:

        World(const unsigned int entityVectorSize = 1024):
        m_transformSystem(*this){
            m_entities.reserve(entityVectorSize);
        }

        EntityHandle CreateEntity();
        void RemoveEntity(EntityHandle handle);

        bool DoesEntityExist(EntityHandle handle) const {
            return std::find(m_entities.begin(), m_entities.end(), handle) != m_entities.end();
        }

        template<typename T>
        std::shared_ptr<T> CreateComponent(EntityHandle tiedHandle) {
            if (!DoesEntityExist(tiedHandle)) return nullptr;

            auto component = std::make_shared<T>(tiedHandle, *this);
            auto interface = std::dynamic_pointer_cast<IComponent>(component);

            if (!m_components.contains(interface->GetName())) {
                m_components[interface->GetName()] = std::vector<std::shared_ptr<IComponent> >();
                m_components.at(interface->GetName()).resize(1024);
            }

            if (m_components.at(interface->GetName()).size() <= tiedHandle.GetId()) {
                m_components.at(interface->GetName()).resize(m_components.at(interface->GetName()).size() * 2);
            }

            m_components.at(interface->GetName())[tiedHandle.GetId()] = component;
            return component;
        }

        template<typename T>
        void RemoveComponent(EntityHandle tiedHandle) {
            if (!DoesEntityExist(tiedHandle)) return;

            std::vector<std::shared_ptr<IComponent>>& vec = m_components.at(T::NAME);
            vec[tiedHandle.GetId()] = nullptr;
        }

        std::map<std::string, std::vector<std::shared_ptr<IComponent> > >& GetComponentMap() {
            return m_components;
        }

        template<typename T>
        std::weak_ptr<T> GetComponent(EntityHandle handle) {
            if (std::string className = T::NAME; m_components.contains(className)) {
                auto& vec = m_components.at(className);
                if (vec.size() > handle.GetId()) {
                    return std::static_pointer_cast<T>(vec[handle.GetId()]);
                }
            }
            return {};
        }

        EventManager& GetEventManager() {
            return m_eventManager;
        }

        void Update(double deltaTime);
    };
} // JE
