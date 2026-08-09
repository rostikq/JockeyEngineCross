//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once
#include <AL/al.h>

#include "misc/Vector.h"
#include <JEngineDLL.h>

namespace JE {
    class JE_API AudioSource {
    private:
        unsigned int m_sample;
        Vector3 m_position;
        float m_volume = 1.0f;
        float m_maxDistance = 100.0f;

        unsigned int m_sourceId = 0;
    public:
        AudioSource(unsigned int sample, const Vector3& position = Vector3(0,0,0),
            const float& maxDistance = 100.0f, const float& volume = 1.0f);
        ~AudioSource();

        void Play();
        void Stop();

        void SetLoop(const bool& loop);
        void SetSpatial(const bool& spatial);
        void SetPitch(const float& pitch);
    };
} // JE