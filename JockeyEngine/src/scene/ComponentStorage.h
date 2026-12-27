//
// Created by rostikq on 12/16/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <span>
#include <vector>
#include "ecs/EntityHandle.h"
#include "IComponentStorage.h"

namespace JE {
    class EntityHandle;
    class Scene;

    template <typename T>
    requires std::derived_from<T, IComponent>
    class JE_API ComponentStorage : public IComponentStorage {
    private:
        constexpr static uint32_t no_component = UINT32_MAX;

        std::vector<uint32_t> m_sparse;
        std::vector<EntityHandle> m_dense;
        std::vector<T> m_components;

        JE::Scene& m_world;
    public:
        ComponentStorage(JE::Scene& world) : m_world(world) {
        }

        ComponentStorage(const ComponentStorage&) = delete;
        ComponentStorage& operator=(const ComponentStorage&) = delete;

        ComponentStorage(ComponentStorage&&) = delete;
        ComponentStorage& operator=(ComponentStorage&&) = delete;

        T* CreateComponent(EntityHandle handle) {
            if (handle.GetId() >= m_sparse.size()) {
                m_sparse.resize(handle.GetId() + 1, no_component);
            }
            if (m_sparse[handle.GetId()] != no_component) return nullptr;


            m_sparse[handle.GetId()] = m_components.size();

            m_dense.push_back(handle);
            m_components.emplace_back(handle, m_world);
            return &m_components.back();
        }
        void DestroyComponent(EntityHandle handle) override {
            if (handle.GetId() >= m_sparse.size() ||
                m_sparse[handle.GetId()] == no_component) return;
            auto index = m_sparse[handle.GetId()];

            auto last = m_dense.back();

            if (handle == last) {
                m_dense.pop_back();
                m_sparse[handle.GetId()] = no_component;
                m_components.pop_back();
                return;
            }

            m_dense.pop_back();
            m_sparse[last.GetId()] = index;
            m_sparse[handle.GetId()] = no_component;
            m_dense[index] = last;
            std::destroy_at(&m_components[index]);

            std::construct_at(
                &m_components[index],
                std::move(m_components.back())
            );
            m_components.pop_back();
        }

        void Update(double deltaTime) override {
            for (auto& component : m_components) {
                component.Update(deltaTime);
            }
        }

        T* Get(EntityHandle handle) {
            if (m_sparse.size() < handle.GetId()
                || m_sparse[handle.GetId()] == no_component) return nullptr;
            return &m_components[m_sparse[handle.GetId()]];
        }

        IComponent* GetComponent(uint32_t index) override {
            return &m_components[index];
        }

        size_t GetComponentsSize() override {
            return m_components.size();
        }

        std::span<T> GetComponentsView() {
            return m_components;
        }
    };
} // JE