#include "guild.h"

namespace college {
    Guild::Guild(const char *name) {
        m_name = name;
    }

    Guild::Guild(const Guild &source) {
        *this = source;
    }

    Guild &Guild::operator=(const Guild &source) {
        if (this != &source) {
            delete [] m_members;
            m_members = nullptr;

            m_name = source.m_name;
            m_numMembers = source.m_numMembers;
            m_size = source.m_size;

            if (m_size <= 0){ return *this; }

            m_members = new Character *[m_size];
            for (int i = 0; i < m_size; ++i) {
                m_members[i] = source.m_members[i];
            }
        }
        return *this;
    }

    Guild::Guild(Guild &&source) noexcept {
        *this = std::move(source);
    }

    Guild &Guild::operator=(Guild &&source) noexcept {
        if (this != &source) {
            delete [] m_members;

            m_name = source.m_name;
            m_members = source.m_members;
            m_numMembers = source.m_numMembers;
            m_size = source.m_size;

            source.m_members = nullptr;
            source.m_numMembers = 0;
            source.m_size = 0;
            source.m_name = "";
        }
        return *this;
    }

    Guild::~Guild() {
        delete [] m_members;
    }

    void Guild::addMember(Character *c) {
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

        m_members[m_numMembers] = c;
        ++m_numMembers;
        const int buffedHealth = c->getHealthMax() + 300;
        c->setHealthMax(buffedHealth);
        c->setHealth(buffedHealth);
    }

    void Guild::removeMember(const std::string &c) {
        if (c.empty()) {
            return;
        }

        for (int i = 0; i < m_numMembers; ++i) {
            if (m_members[i]->getName() == c) {
                const int nerfedHealth = m_members[i]->getHealthMax() - 300;
                m_members[i]->setHealthMax(nerfedHealth);

                int nerfedCurrentHealth = m_members[i]->getHealth() - 300;
                m_members[i]->setHealth(nerfedCurrentHealth);

                for (int j = i; j < m_numMembers - 1; ++j) {
                    m_members[j] = m_members[j + 1];
                }

                m_members[m_numMembers - 1] = nullptr;
                --m_numMembers;
            }
        }
    }

    Character *Guild::operator[](size_t idx) const {
        return m_members[idx];
    }

    void Guild::showMembers() const {
        if (m_numMembers == 0 && m_name.empty()) {
            std::cout << "No guild." << std::endl;
            return;
        }

        std::cout << "[Guild] " << m_name << std::endl;
        for (int i = 0; i < m_numMembers; ++i) {
            std::cout << "    " << i + 1 << ": " << *m_members[i] << std::endl;
        }
    }
} // college
