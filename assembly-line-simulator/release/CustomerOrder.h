#ifndef COLLEGE_CUSTOMERORDER_H
#define COLLEGE_CUSTOMERORDER_H
#include <iostream>
#include <string>
#include "Station.h"

namespace college {
    class CustomerOrder {
    public:
        struct Item {
            std::string m_itemName{};
            size_t m_serialNumber{0};
            bool m_isFilled{false};

            Item(const std::string &src) : m_itemName(src) {
            };
        };

        CustomerOrder() = default;

        CustomerOrder(const std::string &str);

        CustomerOrder(const CustomerOrder &src);

        CustomerOrder &operator=(const std::string &str) = delete;

        ~CustomerOrder();

        CustomerOrder(CustomerOrder &&src) noexcept;

        CustomerOrder &operator=(CustomerOrder &&src) noexcept;

        bool isOrderFilled() const;

        bool isItemFilled(const std::string &itemName) const;

        void fillItem(Station &station, std::ostream &os) const;

        void display(std::ostream &os) const;

    private:
        std::string m_name{};
        std::string m_product{};
        size_t m_cntItem{};
        Item **m_lstItem{nullptr};
        static size_t m_widthField;
    };
}
#endif // !COLLEGE_CUSTOMERORDER_H
