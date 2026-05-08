#include <iomanip>
#include "Utilities.h"
#include "Station.h"

namespace college {
    size_t Station::m_widthField = 0;
    unsigned int Station::id_generator = 0;

    Station::Station(const std::string &str) {
        Utilities util;
        bool more = true;
        size_t next_pos = 0u;
        m_stationID = ++id_generator;

        m_stationName = util.extractToken(str, next_pos, more);
        if (m_stationName.empty()) throw std::string("Station name cannot be empty");
        if (!more) throw std::string("Invalid station record: missing fields");

        m_stationSN = std::stoi(util.extractToken(str, next_pos, more));
        if (!more) throw std::string("Invalid station record: missing fields");

        m_stationStock = std::stoi(util.extractToken(str, next_pos, more));
        if (util.getFieldWidth() > m_widthField) {
            m_widthField = util.getFieldWidth();
        }
        if (!more) throw std::string("Invalid station record: missing description");

        m_stationDesc = util.extractToken(str, next_pos, more);
        if (m_stationDesc.empty()) throw std::string("Station description cannot be empty");
    }

    const std::string &Station::getItemName() const {
        return m_stationName;
    }

    size_t Station::getNextSerialNumber() {
        return m_stationSN++;
    }

    size_t Station::getQuantity() const {
        return m_stationStock;
    }

    void Station::updateQuantity() {
        if (m_stationStock > 0) {
            m_stationStock--;
        }
    }

    void Station::display(std::ostream &os, bool full) const {
        os << std::right << std::setw(3) << std::setfill('0') << m_stationID << " | "
           << std::left << std::setfill(' ') << std::setw(m_widthField) << m_stationName << " | "
           << std::right << std::setw(6) << std::setfill('0') << m_stationSN << " | ";
        if (full) {
            os << std::setw(4) << std::setfill(' ') << std::right << m_stationStock << " | " << m_stationDesc;
        }
        os << std::endl;
    }
}
