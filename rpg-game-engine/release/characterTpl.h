#ifndef COLLEGE_CHARACTERTPL_H
#define COLLEGE_CHARACTERTPL_H
#include "character.h"

namespace college {
    template<typename T>
    class CharacterTpl : public Character {
        int m_healthMax{};
        T m_health{};

    public:
        CharacterTpl(const int healthMax, const char *name) : Character(name) {
            m_healthMax = healthMax;
            m_health = m_healthMax;
        }

        void takeDamage(int dmg) override {
            m_health -= dmg;
            if (m_health <= 0) {
                std::cout << "    " << getName() << " has been defeated!" << std::endl;
                m_health = 0;
                return;
            }

            std::cout << "    " << getName() << "" << " took " << dmg << " damage, " << m_health << " health "
                    "remaining." <<
                    std::endl;
        }

        int getHealth() const override {
            return static_cast<int>(m_health);
        }

        int getHealthMax() const override {
            return m_healthMax;
        }

        void setHealth(int health) override {
            m_health = health;
        }

        void setHealthMax(int healthMax) override {
            m_healthMax = healthMax;
        }
    };
} // college

#endif //COLLEGE_CHARACTERTPL_H
