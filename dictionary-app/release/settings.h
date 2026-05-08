#ifndef COLLEGE_SETTINGS_H
#define COLLEGE_SETTINGS_H
#include <string>

namespace college {
    class Settings {
    public:
        bool m_show_all{false};
        bool m_verbose{false};
        std::string m_time_units{"nanoseconds"};
    };

    extern Settings g_settings;
} // college


#endif //COLLEGE_SETTINGS_H
