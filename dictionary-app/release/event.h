
#ifndef COLLEGE_EVENT_H
#define COLLEGE_EVENT_H
#include <chrono>
#include <string>

namespace college {
    class Event {
        std::string eventName{};
        std::chrono::nanoseconds duration{};

    public:
        Event();
        Event(const char* name, const std::chrono::nanoseconds& duration);
        friend std::ostream& operator<<(std::ostream& os, const Event& event);
    };
}

#endif //COLLEGE_EVENT_H
