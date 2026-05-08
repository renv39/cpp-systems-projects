
#ifndef COLLEGE_STATION_H
#define COLLEGE_STATION_H


namespace college {
    class Station {
    public:
        Station(const std::string &str);

        const std::string &getItemName() const;

        size_t getNextSerialNumber();

        size_t getQuantity() const;

        void updateQuantity();

        void display(std::ostream &os, bool full) const;

    private:
        int m_stationID{};
        std::string m_stationName{};
        std::string m_stationDesc{};
        unsigned int m_stationSN{};
        unsigned int m_stationStock{};
        static size_t m_widthField;
        static unsigned int id_generator;
    };
}
#endif // !COLLEGE_STATION_H
