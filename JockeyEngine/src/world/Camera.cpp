//
// Created by rostikq on 7/12/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "Camera.h"
#include <glm/glm.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

#include "core/Logger.h"

namespace JE {
    Camera::Camera(Vector3 position, float aspectRatio, float fov, float zNear, float zFar) : m_position(position),
    m_aspectRatio(aspectRatio), m_fov(fov), m_zNear(zNear), m_zFar(zFar) {
        RecalculateProjectionMatrix();
        RecalculateViewMatrix();
    }

    Camera::~Camera() {

    }

    void Camera::RecalculateProjectionMatrix() {
        m_projectionMatrix = glm::perspective(glm::radians(m_fov), m_aspectRatio, m_zNear, m_zFar);
    }

    void Camera::RecalculateViewMatrix() {

        float yRad = glm::radians(m_rotation.y);
        float xRad = glm::radians(m_rotation.x);

        m_cameraDirectionVec.z = glm::cos(yRad) * glm::cos(xRad);
        m_cameraDirectionVec.y = glm::sin(xRad);
        m_cameraDirectionVec.x = glm::sin(yRad) * glm::cos(xRad);

        static Vector3 worldUp = Vector3(0.0f, 1.0f, 0.0f);

        m_cameraDirectionVec = glm::normalize(m_cameraDirectionVec);

        Vector3 rightVec = glm::normalize(glm::cross(m_cameraDirectionVec, worldUp));
        Vector3 upVec = glm::normalize(glm::cross(rightVec, m_cameraDirectionVec));

        m_viewMatrix = glm::lookAt(m_position, m_position + m_cameraDirectionVec, upVec);
    }

} // JE