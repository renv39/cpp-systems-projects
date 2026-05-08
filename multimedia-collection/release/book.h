#ifndef COLLEGE_BOOK_H
#define COLLEGE_BOOK_H

#include <string>
#include "mediaItem.h"

namespace college {
    class Book : public MediaItem {
        std::string m_author{};
        std::string m_country{};
        double m_price{};

        Book(std::string author, const std::string &title,
             std::string country, double price, unsigned short year,
             const std::string &summary);

    public:
        void display(std::ostream &out) const override;

        static Book *createItem(const std::string &strBook);
    };
}

#endif
