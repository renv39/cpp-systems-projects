#include "timeMonitor.h"

namespace college {
    void TimeMonitor::startEvent(const char *name) {
        this->startTime = std::chrono::steady_clock::now();
        this->eventName = name;
    }

    Event TimeMonitor::stopEvent() {
        this->endTime = std::chrono::steady_clock::now();
        const auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(this->endTime - this->startTime);
        return {this->eventName.c_str(), duration};
    }
} // college
