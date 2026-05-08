
#include "event.h"
#include <iomanip>
#include <iostream>
#include <ostream>
#include "settings.h"

namespace college {
    Event::Event() = default;

    Event::Event(const char *name, const std::chrono::nanoseconds &duration) {
        this->duration = duration;
        this->eventName = name;
    }

    std::ostream &operator<<(std::ostream &os, const Event &event) {
        static int counter = 0;
        counter++;

        int fieldSize = 0;
        long long value = 0;

        std::cout << counter << std::setw(2) << std::right << ": ";
        std::cout << std::setw(40) << std::right << event.eventName << " -> ";

        if (g_settings.m_time_units == "seconds") {
            fieldSize = 2;
            value = std::chrono::duration_cast<std::chrono::seconds>(event.duration).count();
        } else if (g_settings.m_time_units == "milliseconds") {
            fieldSize = 5;
            value = std::chrono::duration_cast<std::chrono::milliseconds>(event.duration).count();
        } else if (g_settings.m_time_units == "microseconds") {
            fieldSize = 8;
            value = std::chrono::duration_cast<std::chrono::microseconds>(event.duration).count();
        } else {
            fieldSize = 11;
            value = event.duration.count();
        }

        std::cout << std::setw(fieldSize) << std::right << value << " " << g_settings.m_time_units << std::left;

        return os;
    }
}
