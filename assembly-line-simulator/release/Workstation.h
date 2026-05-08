#ifndef COLLEGE_WORKSTATION_H
#define COLLEGE_WORKSTATION_H
#include <iostream>
#include <string>
#include <deque>
#include "CustomerOrder.h"
#include "Station.h"


namespace college {
    extern std::deque<CustomerOrder> g_pending;
    extern std::deque<CustomerOrder> g_completed;
    extern std::deque<CustomerOrder> g_incomplete;

    class Workstation : public Station {
    public:
        Workstation(const Workstation &) = delete;

        Workstation &operator=(const Workstation &) = delete;

        Workstation(Workstation &&) = delete;

        Workstation &operator=(Workstation &&) = delete;

        Workstation() = default;

        ~Workstation() = default;

        Workstation(const std::string &str);

        void fill(std::ostream &os);

        bool attemptToMoveOrder();

        void setNextStation(Workstation *station);

        Workstation *getNextStation() const;

        void display(std::ostream &os) const;

        Workstation &operator+=(CustomerOrder &&newOrder);

    private:
        std::deque<CustomerOrder> m_orders{};
        Workstation *m_pNextStation{nullptr};
    };
}
#endif // !COLLEGE_WORKSTATION_H
