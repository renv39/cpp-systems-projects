#ifndef COLLEGE_SETTINGS_H
#define COLLEGE_SETTINGS_H

namespace college {
    struct Settings {
        short m_maxSummaryWidth = 80;
        bool m_tableView = false;
    };

    extern Settings g_settings;
}

#endif
