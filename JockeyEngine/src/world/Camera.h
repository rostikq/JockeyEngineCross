//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"
#include <JEngineDLL.h>

namespace JE {
    class JE_API Camera {
    private:
        Vector3 m_position;
        Vector3 m_rotation;

        Vector3 m_cameraDirectionVec;

        float m_aspectRatio = 4.0f/3.0f;
        float m_zNear = 0.01f;
        float m_zFar = 1000.0f;

        float m_fov = 75.0f;

        Matrix4x4 m_projectionMatrix{1};
        Matrix4x4 m_viewMatrix{1};

        void RecalculateViewMatrix();
        void RecalculateProjectionMatrix();
    public:
        Camera(Vector3 position, float aspectRatio = 4.0f/3.0f, float fov = 75.0f, float zNear = 0.01f, float zFar = 1000.0f);
        ~Camera();

        void SetPosition(Vector3 position) {
            m_position = position;
            RecalculateViewMatrix();
        }
        void SetRotation(Vector3 rotation) {
            m_rotation = rotation;
            m_rotation.x = std::clamp(m_rotation.x, -360.0f, 360.0f);
            m_rotation.y = std::clamp(m_rotation.y, -89.0f, 89.0f);

            float yRad = glm::radians(m_rotation.y);
            float xRad = glm::radians(m_rotation.x);

            m_cameraDirectionVec.z = glm::cos(xRad) * glm::cos(yRad);
            m_cameraDirectionVec.y = glm::sin(yRad);
            m_cameraDirectionVec.x = glm::sin(xRad) * glm::cos(yRad);

            RecalculateViewMatrix();
        }
        void SetFov(float fov) { m_fov = fov; RecalculateProjectionMatrix(); };
        void SetAspectRatio(float aspectRatio) { m_aspectRatio = aspectRatio; RecalculateProjectionMatrix(); };
        void SetZNear(float zNear) { m_zNear = zNear; RecalculateProjectionMatrix(); };
        void SetZFar(float zFar) { m_zFar = zFar; RecalculateProjectionMatrix(); };

        Matrix4x4 GetViewMatrix() const { return m_viewMatrix; };
        Matrix4x4 GetProjectionMatrix() const { return m_projectionMatrix; };

    };
} // JE