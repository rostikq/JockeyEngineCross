//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#pragma once

#include <memory>
#include <dr/dr_wav.h>

#include "IResource.h"
#include "core/Logger.h"
#include <JEngineDLL.h>

namespace JE {
    class JE_API AudioSample : public IResource {
    private:
        int16_t *m_samples = nullptr;
        uint64_t m_PCMCount;
        unsigned int m_channels, m_sampleRate;

        unsigned int buffer;

    public:
        AudioSample(int16_t* samples , uint64_t PCMCount, unsigned int channels, unsigned int sampleRate);
        ~AudioSample();

        unsigned int GetBuffer() { return buffer; }

        static std::shared_ptr<AudioSample> LoadFromWav(const std::string& wavPath);
    };
} // JE