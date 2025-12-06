#include "Logger.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

Logger::Logger(const std::string& filename) : logFile(filename, std::ios::app) {
    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file: " << filename << std::endl;
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const std::string& message, LogLevel level) {
    if (logFile.is_open()) {
        std::time_t now = std::time(nullptr);
        logFile << getCurrentTime() << " [" << logLevelToString(level) << "] " << message << std::endl;
    }
}

void Logger::logError(const std::string& errorMessage) {
    log(errorMessage, LogLevel::ERROR);
}

void Logger::logInfo(const std::string& infoMessage) {
    log(infoMessage, LogLevel::INFO);
}

std::string Logger::getCurrentTime() const {
    std::time_t now = std::time(nullptr);
    char buf[64];
    if (std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now))) {
        return std::string(buf);
    }
    return std::string("");
}

std::string Logger::logLevelToString(Logger::LogLevel level) const {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}