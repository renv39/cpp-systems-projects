#ifndef COLLEGE_GUILD_H
#define COLLEGE_GUILD_H
#include "character.h"

namespace college {
    class Guild {
        Character **m_members{};
        std::string m_name{};
        int m_numMembers{};
        int m_size{};

    public:
        Guild() = default;
        Guild(const char *name);
        Guild(const Guild &source);
        Guild &operator=(const Guild &source);
        Guild(Guild &&source) noexcept;
        Guild &operator=(Guild &&source) noexcept;
        ~Guild();
        void addMember(Character *c);
        void removeMember(const std::string &c);
        Character* operator[](size_t idx) const;
        void showMembers() const;
    };
} // college

#endif //COLLEGE_GUILD_H
