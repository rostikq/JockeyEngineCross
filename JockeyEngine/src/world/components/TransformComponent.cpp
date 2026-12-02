//
// Created by rostikq on 12/1/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "TransformComponent.h"

#include "core/Logger.h"

namespace JE {
    void TransformComponent::AddChild(std::weak_ptr<TransformComponent> pendingChild) {
        if (std::find_if(m_children.begin(), m_children.end(),
                         [pendingChild](std::weak_ptr<TransformComponent> child) {
                             return child.lock() == pendingChild.lock();
                         }) != m_children.end()) {
            Logger::Warn("Transform ", pendingChild.lock()->GetEntityHandle().GetId(), " already belongs to children of "
                         , m_parent.lock()->GetEntityHandle().GetId());
        }
        m_children.push_back(pendingChild);
    }

    void TransformComponent::RemoveChild(std::weak_ptr<TransformComponent> removingChild) {
        std::erase_if(m_children, [removingChild](std::weak_ptr<TransformComponent> child) {
            return removingChild.lock() == child.lock();
        });
    }

    void TransformComponent::PrintTransformGraph(unsigned int level) const {
        std::cout << std::string(level + 1, '|') << "--"
        << GetName() << '\n';
        for (auto& child : m_children) {
            if (child.lock())
                child.lock()->PrintTransformGraph(level + 1);
        }
    }

    void TransformComponent::UpdateWorldMatrix(bool forceUpdate) {
        if (!m_isDirty && !forceUpdate) return;

        m_isDirty = false;

        if (m_parent.lock()) {
            m_worldMatrix = m_parent.lock()->GetWorldMatrix() * GetLocalMatrix();
        }
        else {
            m_worldMatrix = GetLocalMatrix();
        }
        if (m_children.empty()) return;

        for (auto& child : m_children) {
            if (child.lock())
                child.lock()->UpdateWorldMatrix(true);
        }
    }

    void TransformComponent::SetParent(std::weak_ptr<TransformComponent> parent) {
        if (m_parent.lock() == parent.lock()) return;

        if (m_parent.lock()) {
            m_parent.lock()->RemoveChild(shared_from_this());
        }
        m_parent = parent;
        parent.lock()->AddChild(shared_from_this());
    }
} // JE