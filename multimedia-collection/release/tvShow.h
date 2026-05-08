#ifndef COLLEGE_TVSHOW_H
#define COLLEGE_TVSHOW_H

#include <string>
#include <vector>
#include <list>
#include "mediaItem.h"
#include <algorithm>

namespace college {
    class TvShow;

    struct TvEpisode {
        const TvShow *m_show{};
        unsigned short m_numberOverall{};
        unsigned short m_season{};
        unsigned short m_numberInSeason{};
        std::string m_airDate{};
        unsigned int m_length{};
        std::string m_title{};
        std::string m_summary{};
    };

    class TvShow : public MediaItem {
        std::string m_id{};
        std::vector<TvEpisode> m_episodes{};

        TvShow(std::string id, std::string title,
               unsigned short year, std::string summary);

    public:
        void display(std::ostream &out) const override;

        static TvShow *createItem(const std::string &strShow);

        template<typename Collection_t>
        static void addEpisode(Collection_t &col, const std::string &strEpisode);

        double getEpisodeAverageLength() const;

        std::list<std::string> getLongEpisodes() const;

        const std::string &getId() const { return m_id; }
    };

    template<typename Collection_t>
    void TvShow::addEpisode(Collection_t &col, const std::string &strEpisode) {
        std::string temp = strEpisode;
        trim(temp);

        if (temp.empty() || temp[0] == '#')
            throw "Not a valid episode.";

        temp = strEpisode;

        TvEpisode episode;
        std::string showId;

        // Extract show ID
        size_t pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        showId = temp.substr(0, pos);
        trim(showId);
        temp = temp.substr(pos + 1);


        // Extract episode number overall
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        std::string numStr = temp.substr(0, pos);
        trim(numStr);
        episode.m_numberOverall = std::stoi(numStr);
        temp = temp.substr(pos + 1);


        // Extract season
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        std::string seasonStr = temp.substr(0, pos);
        trim(seasonStr);
        if (seasonStr.empty())
            episode.m_season = 1;
        else
            episode.m_season = std::stoi(seasonStr);
        temp = temp.substr(pos + 1);


        // Extract episode number in season
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        numStr = temp.substr(0, pos);
        trim(numStr);
        episode.m_numberInSeason = std::stoi(numStr);
        temp = temp.substr(pos + 1);

        // Extract air date
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        episode.m_airDate = temp.substr(0, pos);
        trim(episode.m_airDate);
        temp = temp.substr(pos + 1);

        // Extract length (format: HH:MM:SS)
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        std::string lengthStr = temp.substr(0, pos);
        trim(lengthStr);


        // Convert commas to colons so we only parse one format
        // One of the episodes in the csv file has a dot in its length.
        std::replace(lengthStr.begin(), lengthStr.end(), '.', ':');

        // Parse HH:MM:SS format
        unsigned int hours = 0, minutes = 0, seconds = 0;
        size_t colon1 = lengthStr.find(':');
        if (colon1 != std::string::npos) {
            hours = std::stoi(lengthStr.substr(0, colon1));
            size_t colon2 = lengthStr.find(':', colon1 + 1);
            if (colon2 != std::string::npos) {
                minutes = std::stoi(lengthStr.substr(colon1 + 1, colon2 - colon1 - 1));
                seconds = std::stoi(lengthStr.substr(colon2 + 1));
            }
        }
        episode.m_length = hours * 3600 + minutes * 60 + seconds;

        temp = temp.substr(pos + 1);

        // Extract title
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid episode.";
        episode.m_title = temp.substr(0, pos);
        trim(episode.m_title);
        temp = temp.substr(pos + 1);

        // Extract summary
        episode.m_summary = temp;
        trim(episode.m_summary);

        // Remove any trailing \r or \n that trim() doesn't handle
        while (!episode.m_summary.empty() &&
               (episode.m_summary.back() == '\r' || episode.m_summary.back() == '\n'))
            episode.m_summary.pop_back();

        // Find the TV show in the collection
        TvShow *show = nullptr;
        for (size_t i = 0; i < col.size(); ++i) {
            TvShow *tvShow = dynamic_cast<TvShow *>(col[i]);
            if (tvShow && tvShow->getId() == showId) {
                show = tvShow;
                break;
            }
        }

        if (show == nullptr)
            throw std::string("Show with ID [" + showId + "] not found in the collection.");

        episode.m_show = show;
        show->m_episodes.push_back(episode);
    }
}

#endif
