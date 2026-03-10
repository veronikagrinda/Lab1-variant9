#include "EventDispatcher.h"

EventDispatcher& EventDispatcher::instance() {
    static EventDispatcher inst;
    return inst;
}

void EventDispatcher::subscribe(const std::function<void(const std::string&)>& listener) {
    std::lock_guard<std::mutex> lock(mtx);
    listeners.push_back(listener);
}

void EventDispatcher::notify(const std::string& event) {
    std::lock_guard<std::mutex> lock(mtx);
    for (const auto& listener : listeners) {
        listener(event);
    }
}