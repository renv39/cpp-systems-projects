#include "logger.h"
#include <iostream>
#include <ostream>

namespace college {
    Logger::Logger() = default;

    Logger::~Logger() {
        delete [] this->events;
        this->events = nullptr;
    }

    Logger::Logger(Logger &&src) noexcept {
        *this = std::move(src);
    }

    Logger &Logger::operator=(Logger &&src) noexcept {
        if (this != &src) {
            delete [] this->events;
            this->events = nullptr;

            this->events = src.events;
            this->numEvents = src.numEvents;

            src.events = nullptr;
            src.numEvents = 0;
        }
        return *this;
    }

    void Logger::addEvent(const Event &event) {
        if (this->numEvents < static_cast<int>(this->size)) {
            this->events[this->numEvents] = event;
            this->numEvents++;
            return;
        }

        auto *tempEventArray = new Event[this->size + 5]{};

        for (int i = 0; i < this->numEvents; i++) {
            tempEventArray[i] = this->events[i];
        }

        tempEventArray[this->numEvents] = event;
        this->numEvents++;

        delete [] this->events;
        this->events = nullptr;

        this->events = tempEventArray;
        tempEventArray = nullptr;

        this->size += 5;
    }

    std::ostream &operator<<(std::ostream &os, const Logger &logger) {
        for (int i = 0; i < logger.numEvents; ++i) {
            os << logger.events[i] << std::endl;
        }
        return os;
    }
} // college
