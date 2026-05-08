#include <fstream>
#include <vector>
#include <algorithm>
#include "Utilities.h"
#include "Station.h"
#include "Workstation.h"
#include "LineManager.h"

namespace college {
    LineManager::LineManager(const std::string &file, const std::vector<Workstation *> &stations) {
        std::ifstream filename(file);
        if (!filename)
            throw std::string("Unable to open file [") + file + "]";

        std::string record{};

        auto findStation = [&stations](const std::string &name) {
            return std::find_if(stations.begin(), stations.end(),
                                [&name](const Workstation *ws) { return ws->getItemName() == name; });
        };

        try {
            Utilities util;
            util.setDelimiter('|');
            while (std::getline(filename, record)) {
                if (record.empty()) continue;

                bool more = true;
                size_t next_pos = 0;

                std::string st = util.extractToken(record, next_pos, more);
                auto it = findStation(st);

                if (it != stations.end()) {
                    m_activeLine.push_back(*it);
                    if (more) {
                        st = util.extractToken(record, next_pos, more);
                        auto it2 = findStation(st);
                        if (it2 != stations.end())
                            m_activeLine.back()->setNextStation(*it2);
                    }
                }
            }
        } catch (...) {
            throw "Encountered Unknown Error";
        }

        auto &line = m_activeLine;

        auto it = std::find_if(line.begin(), line.end(),
                               [&line](Workstation *workstation) {
                                   return std::none_of(line.begin(), line.end(),
                                                       [workstation](Workstation *next) {
                                                           return workstation == next->getNextStation();
                                                       });
                               });
        m_firstStation = *it;
        m_cntCustomerOrder = g_pending.size();
    }

    void LineManager::reorderStations() {
        std::vector<Workstation *> reorderedST;
        for (Workstation *workstation = m_firstStation; workstation != nullptr;
             workstation = workstation->getNextStation()) {
            reorderedST.push_back(workstation);
        }
        m_activeLine = reorderedST;
    }

    bool LineManager::run(std::ostream &os) {
        bool done = false;
        static size_t nOfLoops = 0;
        nOfLoops++;
        os << "Line Manager Iteration: " << nOfLoops << std::endl;
        if (!g_pending.empty()) {
            *m_firstStation += std::move(g_pending.front());
            g_pending.pop_front();
        }
        for (auto workstation: m_activeLine) {
            workstation->fill(os);
        }
        for (auto workstation: m_activeLine) {
            workstation->attemptToMoveOrder();
        }
        if (g_completed.size() + g_incomplete.size() == m_cntCustomerOrder) {
            done = true;
        }
        return done;
    }

    void LineManager::display(std::ostream &os) const {
        for (auto &workstation: m_activeLine) {
            workstation->display(os);
        }
    }
}
