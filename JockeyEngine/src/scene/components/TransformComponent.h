//
// Created by rostikq on 12/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include "scene/ecs/IComponent.h"
#include "scene/events/PositionNewEvent.h"
#include "scene/events/RotationNewEvent.h"

namespace JE {
    class Scene;

    class JE_API TransformComponent : public IComponent {
        Vector3 m_localPosition{0};
        Quaternion m_localRotation{Vector3{0}};
        Vector3 m_localScale{1};

        Vector3 m_position{0};
        Quaternion m_rotation{Vector3{0}};
        Vector3 m_scale{1};

        Matrix4x4 m_worldMatrix{1};

        EntityHandle m_parent = EntityHandle::Null();
        std::vector<EntityHandle > m_children;

        bool m_isDirty = true;

        void AddChild(EntityHandle pendingChild);

        void RemoveChild(EntityHandle removingChild);

        void ClearChildren() {
            m_children.clear();
        }

        Matrix4x4 GetLocalMatrix() const {
            Matrix4x4 translation = glm::translate(Matrix4x4(1.0f), m_localPosition);
            Matrix4x4 rotation    = toMat4(m_localRotation);
            Matrix4x4 scale       = glm::scale(Matrix4x4(1.0f), m_localScale);

            return translation * rotation * scale;
        }

        void RecalculateWorldTransform();

    public:
        static constexpr const char* NAME = "TransformComponent";

        std::string GetName() const override { return NAME; }

        TransformComponent(EntityHandle handle, Scene& world) : IComponent(handle, world) {}

        void PrintTransformGraph(unsigned int level = 0) const;

        Vector3 GetLocalPosition() const { return m_localPosition; }
        Quaternion GetLocalRotation() const { return m_localRotation; }
        Vector3 GetLocalScale() const { return m_localScale; }

        void Update(double deltaTime) override {
            UpdateWorldMatrix();
        }

        void LookAt(Vector3 target) {
            Vector3 dir =  target - m_localPosition;
            dir = glm::normalize(dir);
            Quaternion rotation = glm::quatLookAt(dir, Vector3(0, 1, 0));
            SetLocalRotation(rotation);
        }


        void UpdateWorldMatrix(bool forceUpdate = false);

        Matrix4x4 GetWorldMatrix() const { return m_worldMatrix; }

        void SetLocalPosition(Vector3 position);

        void SetLocalRotation(Quaternion rotation);

        void SetLocalRotation(Vector3 rotation);

        void SetLocalScale(Vector3 scale);

        void SetParent(EntityHandle parent);

        Vector3 GetPosition() const;
        Quaternion GetRotation() const;
        Vector3 GetScale() const;

    };
} // JE