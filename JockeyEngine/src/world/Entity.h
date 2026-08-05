//
// Created by rostikq on 6/9/2026.
//

#pragma once

#include <JEngineDLL.h>
#include <set>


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

    public:
        size_t id{};

        Entity(Vector3 position, World* world) : m_position(position), m_world(world) {

        }
        virtual ~Entity() = default;

        void SetPosition(Vector3 position) {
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
            if (SqrLength(offset) < 1e-5f ) return;
            m_position += offset;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }

        virtual void SetRotation(Vector3 rotation) {
            Rotate(rotation - m_rotation);
        }

        virtual void Rotate(Vector3 rotation) {
            if (SqrLength(rotation) < 1e-5f) return;
            m_rotation += rotation;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }

        virtual void SetSize(Vector3 size) {
            m_size = size;
            SetFlags(ENTITY_DIRTY_TRANSFORM);
        }


        Vector3 GetPosition() const { return m_position; }
        Vector3 GetRotation() const { return m_rotation; }
        Vector3 GetSize() const { return m_size; }
    };
}

