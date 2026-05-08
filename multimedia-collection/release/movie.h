#ifndef COLLEGE_MOVIE_H
#define COLLEGE_MOVIE_H

#include <string>
#include "mediaItem.h"

namespace college {
    class Movie : public MediaItem {
        Movie(const std::string &title, unsigned short year, const std::string &summary);

    public:
        void display(std::ostream& out) const override;

        static Movie *createItem(const std::string &strMovie);
    };
}

#endif
