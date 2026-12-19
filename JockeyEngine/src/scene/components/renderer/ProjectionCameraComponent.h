//
// Created by rostikq on 12/2/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <memory>

#include "misc/Vector.h"
#include "scene/Scene.h"
#include "scene/ecs/IComponent.h"
#include "scene/components/TransformComponent.h"
#include  <glm/gtx/matrix_decompose.hpp>

#include "core/IListener.h"
#include "scene/events/PositionNewEvent.h"
#include "scene/events/RotationNewEvent.h"

namespace JE {
    class JE_API ProjectionCameraComponent : public IComponent, public IListener {
    private:

        Matrix4x4 m_projectionMatrix{1};
        Matrix4x4 m_viewMatrix{1};
        Vector3 m_direction{0, 0, -1};
        Vector3 m_up{0, 1, 0};
        Vector3 m_right{1, 0, 0};

        float m_fov = 90.0f;
        float m_aspectRatio = 4.0f / 3.0f;
        float m_nearPlane = 0.1f;
        float m_farPlane = 100.0f;

        void RecalculateProjectionMatrix() {
            m_projectionMatrix = glm::perspective(m_fov, m_aspectRatio, m_nearPlane, m_farPlane);
        }

        void RecalculateViewMatrix() {
            if (!m_world.GetComponent<TransformComponent>(m_entityHandle)) {
                Logger::Warn("[Camera] Transform is missing");
                return;
            }
            auto m_transform = m_world.GetComponent<TransformComponent>(m_entityHandle);
            Vector3 worldPosition;
            Quaternion worldRotation;
            Vector3 worldScale;
            Vector3 skew;
            Vector4 perspective;
            glm::decompose(m_transform->GetWorldMatrix(),
                worldScale,
                worldRotation,
                worldPosition,
                skew, perspective);

            m_direction = worldRotation * Vector3(0, 0, -1);
            m_right = glm::cross(
                    m_direction,
                    Vector3(0, 1, 0));
            m_up = glm::cross(m_right, m_direction);


            m_viewMatrix = glm::lookAt(worldPosition,
                worldPosition + m_direction, m_up);
        }

    public:
        ProjectionCameraComponent(EntityHandle handle, Scene& world) : IComponent(handle, world) {
            m_world.GetEventManager().AddListener(this);
            RecalculateViewMatrix();
            RecalculateProjectionMatrix();
        }

        static constexpr const char* NAME = "ProjectionCameraComponent";

        std::string GetName() const override { return NAME; }

        ProjectionCameraComponent(ProjectionCameraComponent&& ) noexcept = default;

        ~ProjectionCameraComponent() override {
            m_world.GetEventManager().RemoveListener(this);
        }

        void Start() override {
            Logger::Info("[Camera] Scene Camera has started");
            RecalculateViewMatrix();
            RecalculateProjectionMatrix();

            __super::Start();
        }

        void Setup(const float fov, const float aspectRatio, const float nearPlane, const float farPlane) {
            m_fov = fov;
            m_aspectRatio = aspectRatio;
            m_nearPlane = nearPlane;
            m_farPlane = farPlane;

            RecalculateProjectionMatrix();
        }

        Matrix4x4 GetProjectionMatrix() const { return m_projectionMatrix; }

        Matrix4x4 GetViewMatrix() const {
            return m_viewMatrix;
        }


        void Update(double deltaTime) override {

        }

        Vector3 GetDirection() const { return m_direction; }
        Vector3 GetUp() const { return m_up; }
        Vector3 GetRight() const { return m_right; }

        void OnEvent(const Event &event) override {
            switch (event.GetType()) {
                case EventType::POSITION_NEW_EVENT: {
                    auto* positionEvent = static_cast<const PositionNewEvent*>(&event);
                    if (positionEvent->author == m_entityHandle) {
                        RecalculateViewMatrix();
                    }
                }
                    break;
                case EventType::ROTATION_NEW_EVENT:
                    auto* rotationEvent = static_cast<const RotationNewEvent*>(&event);
                    if (rotationEvent->author == m_entityHandle) {
                        RecalculateViewMatrix();
                    }
                    break;
            }
        }
    };
} // JE