#ifndef COLLEGE_LOGGER_H
#define COLLEGE_LOGGER_H
#include "event.h"

namespace college {
    class Logger {
        Event* events{};
        int numEvents{};
        size_t size{};

    public:
        Logger();
        ~Logger();
        Logger(Logger&& src) noexcept;
        Logger& operator=(Logger&& src) noexcept;
        Logger(const Logger &src) = delete;
        Logger& operator=(const Logger &src) = delete;
        void addEvent(const Event& event);
        friend std::ostream& operator<<(std::ostream& os, const Logger& logger);
    };
} // college

#endif //COLLEGE_LOGGER_H