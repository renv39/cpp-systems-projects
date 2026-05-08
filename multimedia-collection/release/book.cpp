#include <iomanip>
#include <sstream>
#include <utility>
#include "book.h"
#include "settings.h"

namespace college {
    Book::Book(std::string author, const std::string &title,
               std::string country, const double price, unsigned short year,
               const std::string &summary)
        : MediaItem(title, summary, year), m_author(std::move(author)), m_country(std::move(country)), m_price(price) {
    }

    void Book::display(std::ostream &out) const {
        if (g_settings.m_tableView) {
            out << "B | ";
            out << std::left << std::setfill('.');
            out << std::setw(50) << this->getTitle() << " | ";
            out << std::right << std::setfill(' ');
            out << std::setw(2) << this->m_country << " | ";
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
            out << this->getTitle() << " [" << this->getYear() << "] [";
            out << m_author << "] [" << m_country << "] [" << m_price << "]\n";
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << "" << '\n';
            while (pos < this->getSummary().size()) {
                out << "    " << this->getSummary().substr(pos, g_settings.m_maxSummaryWidth) << '\n';
                pos += g_settings.m_maxSummaryWidth;
            }
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << ""
                    << std::setfill(' ') << '\n';
        }
    }

    Book *Book::createItem(const std::string &strBook) {
        std::string temp = strBook;
        trim(temp);

        if (temp.empty() || temp[0] == '#')
            throw "Not a valid book.";

        double price = 0.0;
        unsigned short year = 0;

        // Extract author
        size_t pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid book.";
        std::string author = temp.substr(0, pos);
        trim(author);
        temp = temp.substr(pos + 1);

        // Extract title
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid book.";
        std::string title = temp.substr(0, pos);
        trim(title);
        temp = temp.substr(pos + 1);

        // Extract country
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid book.";
        std::string country = temp.substr(0, pos);
        trim(country);
        temp = temp.substr(pos + 1);

        // Extract price
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid book.";
        std::string priceStr = temp.substr(0, pos);
        trim(priceStr);
        price = std::stod(priceStr);
        temp = temp.substr(pos + 1);

        // Extract year
        pos = temp.find(',');
        if (pos == std::string::npos) throw "Not a valid book.";
        std::string yearStr = temp.substr(0, pos);
        trim(yearStr);
        year = std::stoi(yearStr);
        temp = temp.substr(pos + 1);

        // Extract summary (rest of the string)
        std::string summary = temp;
        trim(summary);

        return new Book(author, title, country, price, year, summary);
    }
}
