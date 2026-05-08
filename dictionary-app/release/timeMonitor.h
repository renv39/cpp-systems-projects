#ifndef COLLEGE_TIMEMONITOR_H
#define COLLEGE_TIMEMONITOR_H
#include <chrono>
#include "event.h"

namespace college {
    class TimeMonitor {
        std::string eventName{};
        std::chrono::steady_clock::time_point startTime{};
        std::chrono::steady_clock::time_point endTime{};

    public:
        void startEvent(const char *name);
        Event stopEvent();
    };
} // college

#endif //COLLEGE_TIMEMONITOR_H
