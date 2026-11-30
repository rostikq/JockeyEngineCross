//
// Created by rostikq on 8/7/2026.
// Copyright (c) Definitely Not A Corporation 
// All rights reserved
//

#include "AudioSample.h"

#include <al.h>

namespace JE {
    std::shared_ptr<AudioSample> AudioSample::LoadFromWav(const std::string& wavPath) {
        drwav_uint64 totalPCMFrameCount;
        unsigned int channels;
        unsigned int sampleRate;


        int16_t* samples = drwav_open_file_and_read_pcm_frames_s16(
    wavPath.c_str(),
        &channels,
        &sampleRate,
        &totalPCMFrameCount,
    nullptr
);

        if (!samples) {
            Logger::Error("[AudioSample] Failed to load audio sample from wav file: ", wavPath);
            return nullptr;
        }

        AudioSample* audioSample = new AudioSample(samples, totalPCMFrameCount, channels, sampleRate);
        Logger::Info("[AudioSample] Loaded " , wavPath, "\n", channels, " channels;\nRate: " , sampleRate, "\nTotal size: ", totalPCMFrameCount * channels * sizeof(uint16_t) );

        drwav_free(samples, nullptr);


        return std::shared_ptr<AudioSample>(audioSample);

    }

    AudioSample::AudioSample(int16_t *samples, uint64_t PCMCount, unsigned int channels, unsigned int sampleRate):
    m_samples(samples), m_PCMCount(PCMCount), m_channels(channels), m_sampleRate(sampleRate){
        ALenum format;

        format = (channels == 1) ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;

        alGenBuffers(1, &buffer);

        alBufferData(buffer, format, m_samples,
            m_PCMCount * m_channels * sizeof(int16_t), m_sampleRate);
    }

    AudioSample::~AudioSample() {
        alDeleteBuffers(1, &buffer);
    }
};// JE