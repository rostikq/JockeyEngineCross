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

        enum class LogLevel {
            INFO,
            WARNING,
            ERROR,
            FATAL,
        };

        Logger() = default;
        ~Logger() = default;

        static std::ofstream m_logFile;
        static std::mutex m_logFileMutex;

        static bool m_logging;

        static std::string GetFormattedTime(std::chrono::system_clock::time_point now) {
            std::time_t time_now = std::chrono::system_clock::to_time_t(now);
            std::tm local_tm = *std::localtime(&time_now);
            char time_buffer[128] {};
            std::strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", &local_tm);
            return time_buffer;
        }
    public:

        static void StartLogging(const std::string& filename);
        static void TerminateLogging();

        template<typename... Args>
        static void Info(Args&&... args) {
            std::stringstream stream;

            (stream << ... << std::forward<Args>(args));
            Log(stream.str(), LogLevel::INFO);
        }

        template<typename... Args>
        static void Warn(Args&&... args) {
            std::stringstream stream;

            (stream << ... << std::forward<Args>(args));
            Log(stream.str(), LogLevel::WARNING);
        }

        template<typename... Args>
        static void Error(Args&&... args) {
            std::stringstream stream;

            (stream << ... << std::forward<Args>(args));
            Log(stream.str(), LogLevel::ERROR);
        }


        static void Log(std::string message, LogLevel logLevel) {
            if (!m_logging) return;
            std::lock_guard lock(m_logFileMutex);

            std::string timeBuffer = GetFormattedTime(std::chrono::system_clock::now());
            std::stringstream stream;

            std::string levelString = [logLevel](){
                switch (logLevel) {
                    case LogLevel::INFO: return "\033[34mINFO\033[0m";
                    case LogLevel::WARNING: return "\033[33mWARNING\033[0m";
                    case LogLevel::ERROR: return "\033[31mERROR\033[0m";
                    default: return "\033[34UNKNOWN\033[0m";
                }
            }();

            stream << "[" + timeBuffer + "] ";
            stream << levelString + " ";
            stream << message;
            stream << '\n';
            m_logFile << stream.str();
            m_logFile.flush();
            std::cout << stream.str();
        }

    };
}