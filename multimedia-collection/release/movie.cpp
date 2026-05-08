#include <iomanip>
#include "movie.h"
#include "settings.h"

namespace college {
    Movie::Movie(const std::string &title, const unsigned short year, const std::string &summary)
        : MediaItem(title, summary, year) {
    }

    void Movie::display(std::ostream &out) const {
        if (g_settings.m_tableView) {
            out << "M | ";
            out << std::left << std::setfill('.');
            out << std::setw(50) << this->getTitle() << " | ";
            out << std::right << std::setfill(' ');
            out << std::setw(9) << this->getYear() << " | ";
            out << std::left;
            if (g_settings.m_maxSummaryWidth > -1) {
                if (static_cast<short>(this->getSummary().size()) <= g_settings.m_maxSummaryWidth)
                    out << this->getSummary();
                else
                    out << this->getSummary().substr(0, g_settings.m_maxSummaryWidth - 3) << "...";
            } else
                out << this->getSummary();
            out << std::endl;
        } else {
            size_t pos = 0;
            out << this->getTitle() << " [" << this->getYear() << "]\n";
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << "" << '\n';
            while (pos < this->getSummary().size()) {
                out << "    " << this->getSummary().substr(pos, g_settings.m_maxSummaryWidth) << '\n';
                pos += g_settings.m_maxSummaryWidth;
            }
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << ""
                    << std::setfill(' ') << '\n';
        }
    }

    Movie *Movie::createItem(const std::string &strMovie) {
        std::string temp = strMovie;
        trim(temp);

        if (temp.empty() || temp[0] == '#')
            throw "Not a valid movie.";

        unsigned short year = 0;

        // Extract title
        size_t pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid movie.";
        std::string title = temp.substr(0, pos);
        trim(title);
        temp = temp.substr(pos + 1);

        // Extract year
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid movie.";
        std::string yearStr = temp.substr(0, pos);
        trim(yearStr);
        year = std::stoi(yearStr);
        temp = temp.substr(pos + 1);

        // Extract summary (rest of the string)
        std::string summary = temp;
        trim(summary);

        return new Movie(title, year, summary);
    }
}
