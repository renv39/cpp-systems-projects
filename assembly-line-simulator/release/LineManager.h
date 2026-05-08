#ifndef COLLEGE_LINEMANAGER_H
#define COLLEGE_LINEMANAGER_H
#include <vector>
#include "Workstation.h"

namespace college {
    class LineManager {
    public:
        LineManager() = default;

        ~LineManager() = default;

        LineManager(const std::string &file, const std::vector<Workstation *> &stations);

        void reorderStations();

        bool run(std::ostream &os);

        void display(std::ostream &os) const;

    private:
        std::vector<Workstation *> m_activeLine{};
        size_t m_cntCustomerOrder{};
        Workstation *m_firstStation{};
    };
}

#endif // !COLLEGE_LINEMANAGER_H
