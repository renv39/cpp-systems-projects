#include "team.h"

namespace college {
    Team::Team(const char *name) {
        m_name = name;
    }

    Team::Team(const Team &source) {
        *this = source;
    }

    Team &Team::operator=(const Team &source) {
        if (this != &source) {
            for (int i = 0; i < m_numMembers; ++i) {
                delete m_members[i];
                m_members[i] = nullptr;
            }

            delete [] m_members;
            m_members = nullptr;

            m_name = source.m_name;
            m_size = source.m_size;
            m_numMembers = source.m_numMembers;

            if (source.m_size <= 0) { return *this; }

            m_members = new Character *[m_size];
            for (int i = 0; i < m_numMembers; ++i) {
                m_members[i] = source.m_members[i]->clone();
            }
        }
        return *this;
    }

    Team::Team(Team &&source) noexcept {
        *this = std::move(source);
    }

    Team &Team::operator=(Team &&source) noexcept {
        if (this != &source) {
            for (int i = 0; i < m_size; ++i) {
                delete m_members[i];
                m_members[i] = nullptr;
            }

            delete [] m_members;
            m_members = nullptr;

            m_members = source.m_members;
            m_name = source.m_name;
            m_size = source.m_size;
            m_numMembers = source.m_numMembers;

            source.m_size = 0;
            source.m_name = "";
            source.m_numMembers = 0;
            source.m_members = nullptr;
        }
        return *this;
    }

    Team::~Team() {
        for (int i = 0; i < m_numMembers; ++i) {
            delete m_members[i];
        }
        delete [] m_members;
    }

    void Team::addMember(const Character *c) {
        if (c == nullptr) {
            return;
        }

        for (int i = 0; i < m_numMembers; ++i) {
            if (m_members[i]->getName() == c->getName()) {
                return;
            }
        }

        if (m_numMembers == m_size) {
            const int newSize = (m_size == 0) ? 1 : m_size * 2;

            auto **temp = new Character *[newSize];

            for (int i = 0; i < m_numMembers; ++i) {
                temp[i] = m_members[i];
            }

            delete[] m_members;

            m_members = temp;
            m_size = newSize;
        }

        m_members[m_numMembers] = c->clone();
        ++m_numMembers;
    }

    void Team::removeMember(const std::string &c) {
        for (int i = 0; i < m_numMembers; ++i) {
            if (m_members[i]->getName() == c) {
                delete m_members[i];

                for (int j = i; j < m_numMembers - 1; ++j) {
                    m_members[j] = m_members[j + 1];
                }

                m_members[m_numMembers - 1] = nullptr;
                --m_numMembers;
            }
        }
    }

    Character *Team::operator[](size_t idx) const {
        return m_members[idx];
    }

    void Team::showMembers() const {
        if (m_numMembers == 0) {
            std::cout << "No team." << std::endl;
            return;
        }

        std::cout << "[Team] " << m_name << std::endl;
        for (int i = 0; i < m_numMembers; ++i) {
            std::cout << "    " << i + 1 << ": " << *m_members[i] << std::endl;
        }
    }
} // college
