//
// Created by rostikq on 6/24/2026.
//

#include "Logger.h"


namespace JE {
    bool Logger::m_logging = false;
    std::ofstream Logger::m_logFile;
    std::mutex Logger::m_logFileMutex;

    void Logger::StartLogging(const std::string &filename) {
        if (m_logging) return;

        m_logFile.open(filename, std::ofstream::out | std::ofstream::trunc);
        if (!m_logFile.is_open()) {
            std::cout << "Failed to open or create log file" << std::endl;
        }

        m_logging = true;
        Info("Started logging to file: " + filename + " :)");
    }

    void Logger::TerminateLogging() {
        if (!m_logging) return;
        m_logging = false;
        m_logFile.close();
    }
}
