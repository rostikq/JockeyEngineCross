//
// Created by rostikq on 8/13/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include "misc/Vector.h"

namespace JE {
    class DirectionalLight {
    private:
        void RecalculateViewMatrix();
        void RecalculateProjectionMatrix();

        Vector3 m_position;
        Vector3 m_direction;
        Vector3 m_color;


        Matrix4x4 m_viewMatrix;
        Matrix4x4 m_projectionMatrix;

        unsigned int m_shadowMapFBO = 0;
        unsigned int m_shadowMapTextureId = 0;

        bool m_isInitialized = false;

        float m_rectSide;
        unsigned int m_shadowMapResolution;
    public:
        DirectionalLight(
            const Vector3& position,
            const Vector3& direction,
            const Vector3& color,
            float rectSide = 64.0f,
            unsigned int shadowMapRes = 4096.0f);
        ~DirectionalLight() = default;

        void Initialize();

        void SetPosition(const Vector3& position) {
            m_position = position;
            RecalculateViewMatrix();
        }
        void SetDirection(const Vector3& direction) {
            if (length2(m_direction) == 0.0) {
                m_direction = normalize(direction);
            }
            RecalculateViewMatrix();
        }

        void BeginDrawShadowMap();
        void EndDrawShadowMap();

        Matrix4x4& GetViewMatrix() { return m_viewMatrix; }
        Matrix4x4& GetProjectionMatrix() { return m_projectionMatrix; }
        Matrix4x4 GetLightSpaceMatrix() { return m_projectionMatrix * m_viewMatrix; }

        unsigned int GetShadowmapId() { return m_shadowMapTextureId; }
    };
} // JE