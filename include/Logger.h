#pragma once
#include <fstream>
#include <mutex>
#include <string>

enum class LogLevel {
    Error,
    Warn,
    Info,
    Debug
};

class Logger {
private:
    std::ofstream file;
    std::mutex mtx;
    bool debugEnabled = false;
    bool initialized = false;

    Logger() = default;
    std::string currentTime() const;
    std::string levelToString(LogLevel level) const;

public:
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Logger& instance();

    void initialize(const std::string& fileName, bool debugMode);
    void log(LogLevel level, const std::string& message);
    void orderEvent(int orderId, const std::string& event);
    void audit(const std::string& action, const std::string& details);
    void stat(const std::string& statName, double value);
};