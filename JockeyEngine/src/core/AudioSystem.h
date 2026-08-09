//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <AL/al.h>
#include <AL/alc.h>

namespace JE {
    class AudioSystem {
    private:
        bool m_isInitialized = false;

        ALCdevice *m_device = nullptr;
        ALCcontext *m_context = nullptr;

        AudioSystem();
        ~AudioSystem();
    public:
        static AudioSystem& Get() {
            static AudioSystem audioSystem;
            return audioSystem;
        }
    };
} // JE