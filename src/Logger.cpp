#include "Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

Logger& Logger::instance() {
    static Logger inst;
    return inst;
}

std::string Logger::currentTime() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};

#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%a %b %d %H:%M:%S %Y");
    return oss.str();
}

std::string Logger::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::Error: return "ERROR";
        case LogLevel::Warn: return "WARN";
        case LogLevel::Info: return "INFO";
        case LogLevel::Debug: return "DEBUG";
        default: return "INFO";
    }
}

void Logger::initialize(const std::string& fileName, bool debugMode) {
    std::lock_guard<std::mutex> lock(mtx);

    if (initialized) {
        return;
    }

    file.open(fileName, std::ios::app);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open log file: " + fileName);
    }

    debugEnabled = debugMode;
    initialized = true;
}

void Logger::log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mtx);

    if (!initialized) {
        throw std::runtime_error("Logger is not initialized");
    }

    std::string line = "[" + currentTime() + "] [" + levelToString(level) + "] " + message;

    file << line << std::endl;
    file.flush();

    if (debugEnabled || level != LogLevel::Debug) {
        std::cout << line << std::endl;
    }
}

void Logger::orderEvent(int orderId, const std::string& event) {
    log(LogLevel::Info, "[ORDER " + std::to_string(orderId) + "] " + event);
}

void Logger::audit(const std::string& action, const std::string& details) {
    log(LogLevel::Info, "[AUDIT] " + action + " | " + details);
}

void Logger::stat(const std::string& statName, double value) {
    log(LogLevel::Info, "[STAT] " + statName + "=" + std::to_string(value));
}