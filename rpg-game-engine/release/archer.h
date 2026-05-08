#ifndef COLLEGE_ARCHER_H
#define COLLEGE_ARCHER_H
#include "character.h"
#include "characterTpl.h"
#include "health.h"

namespace college {
    template<typename Weapon_t>
    class Archer : public CharacterTpl<college::SuperHealth> {
        int m_baseDefense{};
        int m_baseAttack{};
        Weapon_t m_weapon{};

    public:
        Archer(const char *name, int healthMax, int baseAttack, int baseDefense, Weapon_t weapon) : CharacterTpl(
            healthMax, name) {
            m_baseDefense = baseDefense;
            m_baseAttack = baseAttack;
            m_weapon = weapon;
        }

        int getAttackAmnt() const override {
            return 1.3 * m_baseAttack;
        }

        int getDefenseAmnt() const override {
            return 1.2 * m_baseDefense;
        }

        Character *clone() const override {
            return new Archer(*this);
        }

        void attack(Character *enemy) override {
            std::cout << this->getName() << " is attacking " << enemy->getName() << "." << std::endl;
            const int dmg = getAttackAmnt();
            std::cout << "    Archer deals " << dmg << " ranged damage!" << std::endl;
            enemy->takeDamage(dmg);
        }

        void takeDamage(int dmg) override {
            std::cout << this->getName() << " is attacked for " << dmg << " damage." << std::endl;
            std::cout << "    Archer has a defense of " << getDefenseAmnt() << ". Reducing damage received" <<
                    std::endl;
            int blockedDamage = dmg - this->getDefenseAmnt();
            if (blockedDamage < 0)
                blockedDamage = 0;
            CharacterTpl::takeDamage(blockedDamage);
        }
    };
} // college

#endif //COLLEGE_ARCHER_H
