//
// Created by rostikq on 12/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TransformComponent.h"

#include "core/Logger.h"
#include "glm/gtx/matrix_decompose.hpp"
#include "scene/Scene.h"
#include "scene/events/TransformMatrixChangeEvent.h"

namespace JE {
    void TransformComponent::AddChild(EntityHandle pendingChild) {
        if (std::find(m_children.begin(), m_children.end(), pendingChild) != m_children.end()) return;

        m_children.push_back(pendingChild);
    }

    void TransformComponent::RemoveChild(EntityHandle removingChild) {
        std::erase(m_children, removingChild);
    }

    void TransformComponent::RecalculateWorldTransform() {
        Vector3 skew;
        Vector4 perspective;
        glm::decompose(m_worldMatrix, m_scale, m_rotation, m_position,
            skew, perspective);
    }

    void TransformComponent::PrintTransformGraph(unsigned int level) const {
        std::cout << std::string(level + 1, '|') << "--"
        << GetName() << '\n';
        for (auto& child : m_children) {
            if (!child.IsNull()) {
                m_world.GetComponent<TransformComponent>(child)->PrintTransformGraph(level + 1);
            }
        }
    }

    void TransformComponent::UpdateWorldMatrix(bool forceUpdate) {
        if (!m_isDirty && !forceUpdate) return;

        m_isDirty = false;

        if (!m_parent.IsNull()) {
            if (auto transformPtr = m_world.GetComponent<TransformComponent>(m_parent))
            m_worldMatrix = transformPtr->GetWorldMatrix() * GetLocalMatrix();
        }
        else {
            m_worldMatrix = GetLocalMatrix();
        }
        RecalculateWorldTransform();

        auto event = std::make_shared<TransformMatrixChangeEvent>(m_entityHandle, m_worldMatrix);
        m_world.GetEventManager().PendEvent(event);

        if (m_children.empty()) return;

        for (auto& child : m_children) {
            if (!child.IsNull()) {
                m_world.GetComponent<TransformComponent>(child)->UpdateWorldMatrix(true);
            }
        }
    }

    void TransformComponent::SetLocalPosition(Vector3 position) {
        if (m_localPosition == position) return;

        m_localPosition = position;
        m_isDirty = true;

        UpdateWorldMatrix();

        auto event = std::make_shared<PositionNewEvent>();
        event->author = m_entityHandle;
        event->position = m_localPosition;
        m_world.GetEventManager().PendEvent(event);
    }

    void TransformComponent::SetLocalRotation(Quaternion rotation) {
        if (m_localRotation == rotation) return;
        m_localRotation = rotation;
        m_isDirty = true;
        UpdateWorldMatrix();

        auto event = std::make_shared<RotationNewEvent>();
        event->author = m_entityHandle;
        event->rotation = m_localRotation;
        m_world.GetEventManager().PendEvent(event);
    }

    void TransformComponent::SetLocalRotation(Vector3 rotation) {
        Quaternion quat{rotation};
        SetLocalRotation(quat);
    }

    void TransformComponent::SetLocalScale(Vector3 scale) {
        if (m_localScale == scale) return;
        m_localScale = scale;
        m_isDirty = true;
        UpdateWorldMatrix();
    }

    void TransformComponent::SetParent(EntityHandle parent) {
        m_parent = parent;
    }

    Vector3 TransformComponent::GetPosition() const {
        return m_position;
    }

    Quaternion TransformComponent::GetRotation() const {
        return m_rotation;
    }

    Vector3 TransformComponent::GetScale() const {
        return m_scale;
    }
} // JE