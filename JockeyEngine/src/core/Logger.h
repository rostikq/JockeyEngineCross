#pragma once
//
// Created by rostikq on 6/24/2026.
//

#include <JEngineDLL.h>

#include <chrono>
#include <fstream>
#include <mutex>

namespace JE {
    class JE_API Logger {
    private:
        Logger() = default;
        ~Logger() = default;

        static std::ofstream m_logFile;
        static std::mutex m_logFileMutex;

        static bool m_logging;

    public:

        static void StartLogging(const std::string& filename);
        static void TerminateLogging();

        template<typename... Args>
        static void Log(Args&&... args) {
            if (!m_logging) return;
            std::lock_guard lock(m_logFileMutex);

            std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
            std::time_t time_now = std::chrono::system_clock::to_time_t(now);

            std::tm local_tm = *std::localtime(&time_now);

            char time_buffer[128] {};

            std::strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", &local_tm);


            std::stringstream stream;

            stream << "[" << time_buffer << "] ";
            (stream << ... << std::forward<Args>(args));
            stream << '\n';
            m_logFile << stream.str();
            m_logFile.flush();
            std::cout << stream.str();
        }

    };
}