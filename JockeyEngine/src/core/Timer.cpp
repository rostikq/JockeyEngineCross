//
// Created by rostikq on 7/5/2026.
//

#include "Timer.h"

namespace JE {
    void Timer::Start() {
        m_startTime = std::chrono::steady_clock::now();
    }

    void Timer::Stop() {
        m_elapsedTime = std::chrono::duration<double>(std::chrono::steady_clock::now() - m_startTime).count();
    }
}
