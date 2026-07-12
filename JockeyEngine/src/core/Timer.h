#pragma once
//
// Created by rostikq on 7/5/2026.
//

#include <chrono>

namespace JE {
    class Timer {
        std::chrono::time_point<std::chrono::steady_clock> m_startTime;
        double m_elapsedTime = 0;
    public:
        Timer() = default;

        void Start();
        void Stop();

        double GetElapsedTime() const { return m_elapsedTime; };


    };
}