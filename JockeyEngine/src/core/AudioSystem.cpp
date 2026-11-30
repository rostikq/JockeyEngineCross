//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "AudioSystem.h"

#include "Logger.h"

namespace JE {
    AudioSystem::AudioSystem() {
        ALCdevice *device = alcOpenDevice(nullptr);
        if (device == nullptr) {
            Logger::Error("[AudioSystem] Failed to open audio device.");
            return;
        }

        ALCcontext *context = alcCreateContext(device, nullptr);
        if (context == nullptr) {
            Logger::Error("[AudioSystem] Failed to create audio context.");
            return;
        }

        alcMakeContextCurrent(context);

        Logger::Info("[AudioSystem] Successfully created audio context.");
    }

    AudioSystem::~AudioSystem() {
        if (!m_isInitialized) return;
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(m_context);
        alcCloseDevice(m_device);

        Logger::Info("[AudioSystem] Successfully destroyed audio context.");
    }
} // JE