//
// Created by rostikq on 11/30/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <JEngineDLL.h>
#include <map>

#include "ComponentStorage.h"
#include "IComponentStorage.h"
#include "core/Logger.h"
#include "ecs/EntityHandle.h"

#include "core/EventManager.h"

namespace JE {
    class IComponent;

    class JE_API Scene {
    private:

        int m_entityCurrId = 0;
        std::vector<EntityHandle> m_entities;

        std::map<std::string, std::unique_ptr<IComponentStorage>> m_components;

        EventManager m_eventManager;

        bool m_isInitialized = false;

        template<typename T>
        ComponentStorage<T>* GetComponentStorage() {
            if (!m_components.contains(T::NAME)) {
                m_components[T::NAME] = std::make_unique<ComponentStorage<T>>(*this);
                Logger::Info("[Scene] Created ComponentStorage for ", T::NAME);
                return static_cast<ComponentStorage<T>*>(m_components[T::NAME].get());
            }
            return static_cast<ComponentStorage<T>*>(m_components[T::NAME].get());
        }
    public:

        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        Scene(Scene&&) = delete;
        Scene& operator=(Scene&&) = delete;

        Scene(const unsigned int entityVectorSize = 1024){
            m_entities.reserve(entityVectorSize);
        }

        EntityHandle CreateEntity();
        void RemoveEntity(EntityHandle handle);

        bool DoesEntityExist(EntityHandle handle) const {
            return std::find(m_entities.begin(), m_entities.end(), handle) != m_entities.end();
        }

        template<typename T>
        T* CreateComponent(EntityHandle tiedHandle) {
            if (!DoesEntityExist(tiedHandle)) return nullptr;
            auto* storage = GetComponentStorage<T>();
            return storage->CreateComponent(tiedHandle);;
        }

        template<typename T>
        void RemoveComponent(EntityHandle tiedHandle) {
            if (!DoesEntityExist(tiedHandle)) return;
            auto* storage = GetComponentStorage<T>();
            storage->DestroyComponent(tiedHandle);
        }

        template<typename T>
        T* GetComponent(EntityHandle handle) {
            if (auto* storage = GetComponentStorage<T>()) return storage->Get(handle);
            return nullptr;
        }

        template<typename T>
        std::span<T> GetComponentsView() {
            if (auto* storage = GetComponentStorage<T>()) return storage->GetComponentsView();
            return {};
        }

        EventManager& GetEventManager() {
            return m_eventManager;
        }

        void Update(double deltaTime);
    };
} // JE
