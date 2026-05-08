
#include <iostream>
#include <string>
#include <iomanip>
#include "Station.h"
#include "Utilities.h"
#include "CustomerOrder.h"

#include <algorithm>
#include <vector>

namespace college {
    size_t CustomerOrder::m_widthField = 0;

    CustomerOrder::CustomerOrder(const std::string &str) {
        Utilities util;
        bool more = true;
        size_t next_pos = 0;

        m_name = util.extractToken(str, next_pos, more);
        m_product = util.extractToken(str, next_pos, more);

        std::vector<Item *> items;
        while (more) {
            std::string token = util.extractToken(str, next_pos, more);
            if (!token.empty())
                items.push_back(new Item(token));
        }
        m_cntItem = items.size();
        m_lstItem = new Item *[m_cntItem];
        for (size_t i = 0; i < m_cntItem; ++i)
            m_lstItem[i] = items[i];

        if (util.getFieldWidth() > m_widthField) {
            m_widthField = util.getFieldWidth();
        }
    }

    CustomerOrder::~CustomerOrder() {
        for (size_t i = 0; i < m_cntItem; ++i) {
            delete m_lstItem[i];
        }
        delete[] m_lstItem;
    }

    CustomerOrder::CustomerOrder(const CustomerOrder &src) {
        throw "Copy Constructor";
    }

    CustomerOrder::CustomerOrder(CustomerOrder &&src) noexcept {
        *this = std::move(src);
    }

    CustomerOrder &CustomerOrder::operator=(CustomerOrder &&src) noexcept {
        if (this != &src) {
            if (m_lstItem) {
                for (size_t i = 0; i < m_cntItem; ++i)
                    delete m_lstItem[i];
                delete[] m_lstItem;
                m_lstItem = nullptr;
            }

            m_name = src.m_name;
            m_product = src.m_product;
            m_cntItem = src.m_cntItem;
            m_lstItem = src.m_lstItem;

            src.m_name = "";
            src.m_product = "";
            src.m_cntItem = 0;
            src.m_lstItem = nullptr;
        }
        return *this;
    }

    bool CustomerOrder::isOrderFilled() const {
        return std::all_of(m_lstItem, m_lstItem + m_cntItem,
                           [](const Item *item) { return item->m_isFilled; });
    }

    bool CustomerOrder::isItemFilled(const std::string &itemName) const {
        return std::none_of(m_lstItem, m_lstItem + m_cntItem,
                            [itemName](const Item *item) {
                                return item->m_itemName == itemName && !item->m_isFilled;
                            });
    }

    void CustomerOrder::fillItem(Station &station, std::ostream &os) const {
        for (size_t i = 0; i < m_cntItem; ++i) {
            if (station.getItemName() == m_lstItem[i]->m_itemName && !m_lstItem[i]->m_isFilled) {
                if (station.getQuantity() > 0) {
                    station.updateQuantity();
                    m_lstItem[i]->m_serialNumber = station.getNextSerialNumber();
                    m_lstItem[i]->m_isFilled = true;
                    os << "    Filled " << m_name << ", " << m_product
                            << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                    break; // replaced i = m_cntItem
                } else {
                    os << "    Unable to fill " << m_name << ", " << m_product
                            << " [" << m_lstItem[i]->m_itemName << "]" << std::endl;
                }
            }
        }
    }

    void CustomerOrder::display(std::ostream &os) const {
        os << m_name << " - " << m_product << std::endl;
        for (size_t i = 0; i < m_cntItem; ++i) {
            os << "[" << std::right << std::setw(6) << std::setfill('0') << m_lstItem[i]->m_serialNumber << "] "
                    << std::left << std::setw(m_widthField) << std::setfill(' ') << m_lstItem[i]->m_itemName << " - ";
            if (m_lstItem[i]->m_isFilled) {
                os << "FILLED" << std::endl;
            } else {
                os << "TO BE FILLED" << std::endl;
            }
        }
    }
}
