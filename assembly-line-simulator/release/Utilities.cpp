#include <string>
#include "Utilities.h"

namespace college {
    std::string removeSpace(std::string &str) {
        size_t start = str.find_first_not_of(" \r\t");
        size_t end = str.find_last_not_of(" \r\t");
        str = (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
        return str;
    }

    void Utilities::setFieldWidth(size_t newWidth) {
        m_widthField = newWidth;
    }

    size_t Utilities::getFieldWidth() const {
        return m_widthField;
    }

    std::string Utilities::extractToken(const std::string &str, size_t &next_pos, bool &more) {
        std::string token;
        more = false;

        size_t delim_pos = str.find(m_delimiter, next_pos);

        if (str[next_pos] == m_delimiter) {
            throw next_pos;
        }
        if (str.find(m_delimiter, next_pos) != std::string::npos) {
            token = str.substr(next_pos, delim_pos - next_pos);
            token = removeSpace(token);
            more = true;
            next_pos = delim_pos + 1;
        } else {
            token = str.substr(next_pos, str.length() - next_pos);
            token = removeSpace(token);
        }
        if (token.length() > m_widthField) {
            setFieldWidth(token.length());
        }
        return token;
    }

    void Utilities::setDelimiter(char newDelimiter) {
        m_delimiter = newDelimiter;
    }

    char Utilities::getDelimiter() {
        return m_delimiter;
    }

    char Utilities::m_delimiter = ' ';
}
