#include <iostream>
#include <string>
#include <deque>
#include "CustomerOrder.h"
#include "Station.h"
#include "Workstation.h"

namespace college {
    std::deque<CustomerOrder> g_pending;
    std::deque<CustomerOrder> g_completed;
    std::deque<CustomerOrder> g_incomplete;

    Workstation::Workstation(const std::string &str) : Station(str) {
    }

    void Workstation::fill(std::ostream &os) {
        if (!m_orders.empty()) {
            m_orders.front().fillItem(*this, os);
        }
    }

    bool Workstation::attemptToMoveOrder() {
        bool isMoved = false;
        if (!m_orders.empty() && (m_orders.front().isItemFilled(this->getItemName()) || this->getQuantity() == 0)) {
            isMoved = true;
            if (!m_pNextStation) {
                if (this->m_orders.front().isOrderFilled()) {
                    g_completed.push_back(std::move(m_orders.front()));
                } else {
                    g_incomplete.push_back(std::move(m_orders.front()));
                }
            } else {
                *m_pNextStation += (std::move(m_orders.front()));
            }
            m_orders.pop_front();
        }
        return isMoved;
    }

    void Workstation::setNextStation(Workstation *station) {
        m_pNextStation = station;
    }

    Workstation *Workstation::getNextStation() const { return m_pNextStation; }

    void Workstation::display(std::ostream &os) const {
        if (!m_pNextStation) {
            os << this->getItemName() << " --> End of Line";
        } else {
            os << this->getItemName() << " --> " << this->getNextStation()->getItemName();
        }
        os << std::endl;
    }

    Workstation &Workstation::operator+=(CustomerOrder &&newOrder) {
        m_orders.push_back(std::move(newOrder));
        return *this;
    }
}
