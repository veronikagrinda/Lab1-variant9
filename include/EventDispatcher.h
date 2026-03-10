#pragma once
#include <functional>
#include <mutex>
#include <string>
#include <vector>

class EventDispatcher {
private:
    std::vector<std::function<void(const std::string&)>> listeners;
    std::mutex mtx;

    EventDispatcher() = default;

public:
    EventDispatcher(const EventDispatcher&) = delete;
    EventDispatcher& operator=(const EventDispatcher&) = delete;

    static EventDispatcher& instance();

    void subscribe(const std::function<void(const std::string&)>& listener);
    void notify(const std::string& event);
};