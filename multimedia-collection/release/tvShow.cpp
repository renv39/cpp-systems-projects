#include <iomanip>
#include <numeric>
#include <algorithm>
#include "tvShow.h"
#include "settings.h"

namespace college {
    TvShow::TvShow(std::string id, std::string title,
                   unsigned short year, std::string summary)
        : MediaItem(title, summary, year), m_id(std::move(id)) {
    }

    void TvShow::display(std::ostream &out) const {
        if (g_settings.m_tableView) {
            out << "S | ";
            out << std::left << std::setfill('.');
            out << std::setw(50) << this->getTitle() << " | ";
            out << std::right << std::setfill(' ');
            out << std::setw(2) << this->m_episodes.size() << " | ";
            out << std::setw(4) << this->getYear() << " | ";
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
            for (auto &item: m_episodes) {
                out << std::setfill('0') << std::right;
                out << "    " << 'S' << std::setw(2) << item.m_season
                        << 'E' << std::setw(2) << item.m_numberInSeason << ' ';
                if (item.m_title != "")
                    out << item.m_title << '\n';
                else
                    out << "Episode " << item.m_numberOverall << '\n';

                pos = 0;
                while (pos < item.m_summary.size()) {
                    out << "            " << item.m_summary.substr(pos, g_settings.m_maxSummaryWidth - 8) << '\n';
                    pos += g_settings.m_maxSummaryWidth - 8;
                }
            }
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << ""
                    << std::setfill(' ') << '\n';
        }
    }

    TvShow *TvShow::createItem(const std::string &strShow) {
        std::string temp = strShow;
        trim(temp);

        if (temp.empty() || temp[0] == '#')
            throw "Not a valid show.";

        temp = strShow;

        std::string id, title, summary;
        unsigned short year = 0;

        // Extract ID
        size_t pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid show.";
        id = temp.substr(0, pos);
        trim(id);
        temp = temp.substr(pos + 1);

        // Extract title
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid show.";
        title = temp.substr(0, pos);
        trim(title);
        temp = temp.substr(pos + 1);

        // Extract year
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid show.";
        std::string yearStr = temp.substr(0, pos);
        trim(yearStr);
        year = std::stoi(yearStr);
        temp = temp.substr(pos + 1);

        // Extract summary
        summary = temp;
        trim(summary);

        // Remove any trailing \r or \n that trim() doesn't handle
        while (!summary.empty() && (summary.back() == '\r' || summary.back() == '\n'))
            summary.pop_back();

        return new TvShow(id, title, year, summary);
    }

    double TvShow::getEpisodeAverageLength() const {
        if (m_episodes.empty())
            return 0.0;

        // Using STL algorithm - accumulate to sum all episode lengths
        // Explicitly use double for accumulation to ensure floating-point arithmetic
        double total = std::accumulate(m_episodes.begin(), m_episodes.end(), 0.0,
                                       [](double sum, const TvEpisode &ep) {
                                           return sum + static_cast<double>(ep.m_length);
                                       });

        return total / static_cast<double>(m_episodes.size());
    }

    std::list<std::string> TvShow::getLongEpisodes() const {
        std::list<std::string> result;

        // Using STL algorithms - copy_if and transform
        // First filter episodes >= 3600 seconds (1 hour), then extract titles
        std::vector<TvEpisode> longEpisodes;
        std::copy_if(m_episodes.begin(), m_episodes.end(),
                     std::back_inserter(longEpisodes),
                     [](const TvEpisode &ep) {
                         return ep.m_length >= 3600;
                     });

        // Transform to extract just the titles
        std::transform(longEpisodes.begin(), longEpisodes.end(),
                       std::back_inserter(result),
                       [](const TvEpisode &ep) {
                           return ep.m_title;
                       });

        return result;
    }
}
