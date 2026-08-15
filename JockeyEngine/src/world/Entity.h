//
// Created by rostikq on 6/9/2026.
//

#pragma once

#include <JEngineDLL.h>
#include <set>


#include "Component.h"
#include "core/physics/CollisionInfo.h"
#include "misc/Vector.h"

#define ENTITY_DIRTY_TRANSFORM (1 << 0)

namespace JE {
    class World;

    class JE_API Entity : public std::enable_shared_from_this<Entity>
    {
    protected:
        Vector3 m_position;
        Vector3 m_rotation{0};
        Vector3 m_size{1};

        World* m_world;

        int m_flags = 0;

        bool m_dropsShadow = true;

        std::set<std::shared_ptr<Component>, Component::Compare> m_components;

    public:
        size_t id{};

        Entity(Vector3 position, World* world) : m_position(position), m_world(world) {

        }
        virtual ~Entity() = default;

        virtual void SetPosition(Vector3 position) {
            Move(position - m_position);
        }

        void SetFlags(int flags) {
            m_flags |= flags;
        }

        void ClearFlags(int flags) {
            m_flags &= ~flags;
        }

        void ClearAllFlags() {
            ClearFlags(m_flags);
        }

        bool HasFlags(int flags) {
            return (m_flags & flags);
        }

        virtual void Move(Vector3 offset) {
            m_position += offset;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }

        virtual void SetRotation(Vector3 rotation) {
            Rotate(rotation - m_rotation);
        }

        virtual void Rotate(Vector3 rotation) {
            m_rotation += rotation;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }

        virtual void SetSize(Vector3 size) {
            m_size = size;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }

        template<typename T, typename ... Args>
        std::weak_ptr<T> CreateComponent(Args&&... args) {
            std::shared_ptr<T> component = std::make_shared<T>(this, std::forward<Args>(args)...);

            m_components.insert(component);
            return component;
        }

        template<typename T>
        std::weak_ptr<T> GetComponent() {
            for (auto& component : m_components) {
                if (auto ptr = std::dynamic_pointer_cast<T>(component)) {
                    return ptr;
                }
            }
            return std::weak_ptr<T>();
        }

        template<typename T>
        void RemoveComponent() {
            for (auto& component : m_components ) {
                if (typeid(*component.get()) == typeid(T)) {
                    m_components.erase(component);
                }
            }
        }

        std::set<std::shared_ptr<Component>, Component::Compare>& GetComponents() { return m_components; }

        World* GetWorld() const { return m_world; }

        bool GetDropsShadow() const { return m_dropsShadow; }
        void SetDropsShadow(bool drops) { m_dropsShadow = drops; }

        virtual void OnCollisionEnter(CollisionInfo& info) {
            if (m_components.empty()) return;
            for (auto& component : m_components) {
                component->OnCollisionEnter(info);
            }
        }
        virtual void OnCollisionExit(CollisionInfo& info) {
            if (m_components.empty()) return;
            for (auto& component : m_components) {
                component->OnCollisionExit(info);
            }
        }
        virtual void OnCollisionPersistent(CollisionInfo& info) {
            if (m_components.empty()) return;
            for (auto& component : m_components) {
                component->OnCollisionPersistent(info);
            }
        }

        Vector3 GetPosition() const { return m_position; }
        Vector3 GetRotation() const { return m_rotation; }
        Vector3 GetSize() const { return m_size; }
    };
}

