//
// Created by rostikq on 8/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "DirectionalLight.h"

#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"

namespace JE {
    DirectionalLight::DirectionalLight(const Vector3 &position, const Vector3 &direction, const Vector3 &color,
        float rectSide, unsigned int shadowMapResolution) :
    m_position(position), m_direction(direction), m_color(color), m_rectSide(rectSide),
    m_shadowMapResolution(shadowMapResolution){
        RecalculateProjectionMatrix();
        RecalculateViewMatrix();
    }

    void DirectionalLight::Initialize() {
        glCreateFramebuffers(1, &m_shadowMapFBO);

        glCreateTextures(GL_TEXTURE_2D,1, &m_shadowMapTextureId);
        glTextureStorage2D(m_shadowMapTextureId, 1,
                GL_DEPTH_COMPONENT32F, m_shadowMapResolution, m_shadowMapResolution);

        glTextureParameteri(m_shadowMapTextureId, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTextureParameteri(m_shadowMapTextureId, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

        glTextureParameteri(
    m_shadowMapTextureId,
    GL_TEXTURE_WRAP_S,
    GL_CLAMP_TO_BORDER
);

        glTextureParameteri(
            m_shadowMapTextureId,
            GL_TEXTURE_WRAP_T,
            GL_CLAMP_TO_BORDER
        );

        const float borderColor[] = { 1, 1, 1, 1 };

        glTextureParameterfv(
            m_shadowMapTextureId,
            GL_TEXTURE_BORDER_COLOR,
            borderColor
        );

        glNamedFramebufferTexture(m_shadowMapFBO, GL_DEPTH_ATTACHMENT, m_shadowMapTextureId, 0);
        glNamedFramebufferDrawBuffer(m_shadowMapFBO, GL_NONE);
        glNamedFramebufferReadBuffer(m_shadowMapFBO, GL_NONE);
    }

    void DirectionalLight::RecalculateProjectionMatrix() {
        m_projectionMatrix = glm::ortho(-m_rectSide/2.0f, m_rectSide/2.0f, -m_rectSide/2.0f, m_rectSide/2.0f
            , -256.0f, 256.0f);
    }

    void DirectionalLight::RecalculateViewMatrix() {
        Vector3 rightDirection = glm::cross(m_direction, Vector3(0.0f, 1.0f, 0.0f));
        Vector3 upDirection = glm::cross(rightDirection, m_direction);

        m_viewMatrix = glm::lookAt(m_position + m_direction, m_position, upDirection);
    }

    void DirectionalLight::BeginDrawShadowMap() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_shadowMapFBO);

        glViewport(
        0,
        0,
        m_shadowMapResolution,
        m_shadowMapResolution
    );

        glClear(GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);
    }

    void DirectionalLight::EndDrawShadowMap() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0,0, 1280, 720);
    }
} // JE