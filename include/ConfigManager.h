#pragma once
#include "AppConfig.h"

class ConfigManager {
private:
    AppConfig config;

    ConfigManager() = default;

public:
    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

    static ConfigManager& instance();

    void loadDefaults();
    void setConfig(const AppConfig& cfg);
    const AppConfig& getConfig() const;
};