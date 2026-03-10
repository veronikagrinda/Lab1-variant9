#include "ConfigManager.h"

ConfigManager& ConfigManager::instance() {
    static ConfigManager instance;
    return instance;
}

void ConfigManager::loadDefaults() {
    config = AppConfig{};
}

void ConfigManager::setConfig(const AppConfig& cfg) {
    config = cfg;
}

const AppConfig& ConfigManager::getConfig() const {
    return config;
}