//
// Created by rostikq on 12/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include "world/ecs/IComponent.h"

namespace JE {
    class World;

    class JE_API TransformComponent : public IComponent, public std::enable_shared_from_this<TransformComponent> {
        Vector3 m_localPosition{0};
        Quaternion m_localRotation{Vector3{0}};
        Vector3 m_localScale{1};

        Matrix4x4 m_worldMatrix{1};

        std::weak_ptr<TransformComponent> m_parent;
        std::vector<std::weak_ptr<TransformComponent> > m_children;

        bool m_isDirty = false;

        void AddChild(std::weak_ptr<TransformComponent> pendingChild);

        void RemoveChild(std::weak_ptr<TransformComponent> removingChild);

        void ClearChildren() {
            m_children.clear();
        }

        Matrix4x4 GetLocalMatrix() const {
            Matrix4x4 mtx{1};
            mtx = glm::scale(mtx, m_localScale);
            mtx = glm::translate(mtx, m_localPosition);
            mtx = toMat4(m_localRotation) * mtx;

            return mtx;
        }

    public:
        static constexpr const char* NAME = "TransformComponent";

        std::string GetName() const override { return NAME; }

        TransformComponent(EntityHandle handle, World& world) : IComponent(handle, world) {}

        void PrintTransformGraph(unsigned int level = 0) const;



        Vector3 GetLocalPosition() const { return m_localPosition; }
        Quaternion GetLocalRotation() const { return m_localRotation; }
        Vector3 GetLocalScale() const { return m_localScale; }


        void UpdateWorldMatrix(bool forceUpdate = false);

        Matrix4x4 GetWorldMatrix() const { return m_worldMatrix; }

        void SetLocalPosition(Vector3 position) {
            if (m_localPosition == position) return;

            m_localPosition = position;
            m_isDirty = true;
        }

        void SetLocalRotation(Quaternion rotation) {
            if (m_localRotation == rotation) return;
            m_localRotation = rotation;
            m_isDirty = false;
        }

        void SetLocalRotation(Vector3 rotation) {
            Quaternion quat{rotation};
            if (quat == m_localRotation) return;
            m_localRotation = quat;
            m_isDirty = true;
        }

        void SetLocalScale(Vector3 scale) {
            if (m_localScale == scale) return;
            m_localScale = scale;
            m_isDirty = true;
        }

        void SetParent(std::weak_ptr<TransformComponent> parent);

    };
} // JE