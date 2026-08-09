//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "AudioSource.h"

#include <al.h>

namespace JE {
    AudioSource::AudioSource(unsigned int sample, const Vector3 &position, const float &maxDistance, const float &volume) {
        alGenSources(1, &m_sourceId);
        alSourcef(m_sourceId, AL_PITCH, 1.0f);
        alSourcef(m_sourceId, AL_GAIN, m_volume);
        alSourcei(m_sourceId, AL_LOOPING, AL_FALSE);
        alSourcei(m_sourceId, AL_BUFFER, sample);


        m_sample = sample;
        m_position = position;
        m_volume = volume;
        m_maxDistance = maxDistance;
    }

    AudioSource::~AudioSource() {
        alDeleteSources(1, &m_sourceId);
    }

    void AudioSource::Play() {
        alSourcePlay(m_sourceId);
    }

    void AudioSource::Stop() {
        alSourceStop(m_sourceId);
    }

    void AudioSource::SetLoop(const bool &loop) {
        alSourcei(m_sourceId, AL_LOOPING, loop);
    }

    void AudioSource::SetSpatial(const bool &spatial) {
        alSourcei(m_sourceId, AL_SOURCE_RELATIVE, !spatial);
    }

    void AudioSource::SetPitch(const float &pitch) {
        alSourcef(m_sourceId, AL_PITCH, pitch);
    }
} // JE