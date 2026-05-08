#ifndef COLLEGE_TEAM_H
#define COLLEGE_TEAM_H
#include "characterTpl.h"

namespace college {
    class Team {
        Character **m_members{};
        int m_numMembers{};
        int m_size{};
        std::string m_name{};

    public:
        Team() = default;
        Team(const char *name);
        Team(const Team &);
        Team &operator=(const Team &source);
        Team(Team &&source) noexcept;
        Team &operator=(Team &&source) noexcept;
        ~Team();
        void addMember(const Character *c);
        void removeMember(const std::string &c);
        Character *operator[](size_t idx) const;
        void showMembers() const;
    };
} // college

#endif //COLLEGE_TEAM_H
