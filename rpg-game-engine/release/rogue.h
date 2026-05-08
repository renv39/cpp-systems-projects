#ifndef COLLEGE_ROGUE_H
#define COLLEGE_ROGUE_H
#include "characterTpl.h"
#include "weapons.h"

namespace college {
    template<typename T, typename FirstAbility_t, typename SecondAbility_t>
    class Rogue : public college::CharacterTpl<T> {
        int m_baseDefense{};
        int m_baseAttack{};
        FirstAbility_t m_firstAbility{};
        SecondAbility_t m_secondAbility{};
        college::Dagger m_weapon{};

    public:
        Rogue(const char *name, int healthMax, int baseAttack, int baseDefense) : CharacterTpl<T>(healthMax, name) {
            m_baseAttack = baseAttack;
            m_baseDefense = baseDefense;
        }

        int getAttackAmnt() const override {
            return m_baseAttack + 2 * static_cast<double>(m_weapon);
        }

        int getDefenseAmnt() const override {
            return m_baseDefense;
        }

        Character *clone() const override {
            return new Rogue(*this);
        }

        void attack(Character *enemy) override {
            std::cout << this->getName() << " is attacking " << enemy->getName() << "." << std::endl;
            m_firstAbility.useAbility(this);
            m_secondAbility.useAbility(this);
            int enhancedDmg = this->getAttackAmnt();
            m_firstAbility.transformDamageDealt(enhancedDmg);
            m_secondAbility.transformDamageDealt(enhancedDmg);
            std::cout << "Rogue deals " << enhancedDmg << " melee damage!" << std::endl;
            enemy->takeDamage(enhancedDmg);
        }

        void takeDamage(int dmg) override {
            std::cout << this->getName() << " is attacked for " << dmg << " damage." << std::endl;
            std::cout << "    Rogue has a defense of " << getDefenseAmnt() << ". Reducing damage received." <<
                    std::endl;
            int blockedDmg = dmg - this->getDefenseAmnt();
            if (blockedDmg < 0)
                blockedDmg = 0;
            m_firstAbility.transformDamageReceived(blockedDmg);
            m_secondAbility.transformDamageReceived(blockedDmg);
            CharacterTpl<T>::takeDamage(blockedDmg);
        }
    };
}

#endif //COLLEGE_ROGUE_H
