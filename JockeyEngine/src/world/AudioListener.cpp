//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "AudioListener.h"

#include <al.h>

namespace JE {
    void AudioListener::RecalculateDirectionVectors() {
        float xRad = glm::radians(m_rotationA.x);
        float yRad = glm::radians(m_rotationA.y);
        m_forward.x = glm::sin(yRad) * glm::cos(xRad);
        m_forward.y = glm::sin(xRad);
        m_forward.z = glm::cos(yRad) * glm::cos(xRad);

        Vector3 right = glm::cross(m_forward, Vector3(0,1,0));
        m_up = glm::cross(right, m_forward);
    }

    void AudioListener::UpdateALTransform() {
        alListener3f(AL_POSITION,
            m_position.x,
            m_position.y,
                    m_position.z);

        float orientation[] = {
            m_forward.x, m_forward.y, m_forward.z,
            m_up.x, m_up.y, m_up.z,
        };

        alListenerfv(AL_ORIENTATION, orientation);
    }
} // JE