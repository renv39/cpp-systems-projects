# RPG Game Engine

A C++ RPG game system featuring a templated character hierarchy with three character classes (Barbarian, Archer, Rogue), each with configurable health types, weapons, and special abilities. Demonstrates advanced template programming, polymorphism, composition vs. aggregation, and the clone pattern.

## Demo

> _Demo video coming soon_

## Learning Outcomes

- Designing **class templates with multiple type parameters** — health type, weapon type, and ability types are all compile-time configurable
- Using **type assumptions** in template design — assuming `T` supports `-=`, `static_cast<int>`, and assignment from `int` without requiring explicit interfaces
- Implementing **deep class hierarchies** with abstract base classes: `Character` → `CharacterTpl<T>` → `Barbarian<T, Ability_t, Weapon_t>` / `Archer<Weapon_t>` / `Rogue<T, A1, A2>`
- Understanding **composition vs. aggregation**: `Team` owns its characters (deep copies via `clone()`), `Guild` references them (shallow, with health bonuses on join/leave)
- Implementing the **clone pattern** (`Character* clone() const`) for polymorphic deep copying
- Managing **dynamically allocated arrays of pointers** to abstract types with proper Rule of 5
- Implementing **combat mechanics** with damage reduction chains: base defense → ability transforms → health update

## Technologies

- C++17
- Class templates
- Polymorphism / Abstract classes
- Dynamic arrays of pointers
- Valgrind (memory leak detection)

## My Responsibilities

### `CharacterTpl<T>` (Template Base)
- Templated on health type `T` — works with `int`, `double`, `InfiniteHealth`, `SuperHealth`
- Implemented `takeDamage()`, `getHealth()`, `setHealth()`, `setHealthMax()` — all relying on type assumptions rather than interfaces
- Prints defeat or damage-remaining messages based on health state

### `Barbarian<T, Ability_t, Weapon_t>`
- Dual-wielding character with two weapons and one special ability
- Attack formula: `BASE_ATTACK + WEAPON_1/2 + WEAPON_2/2` using `static_cast<double>` on weapon types
- Attack sequence: activate ability on self → get damage → transform damage via ability → apply to enemy
- Defense sequence: subtract base defense → ability reduces remaining damage → base class updates health

### `Archer<Weapon_t>`
- Fixed health type (`SuperHealth` — damage is halved)
- Attack: `1.3 × BASE_ATTACK` (weapon ignored)
- Defense: `1.2 × BASE_DEFENSE`
- No special abilities

### `Rogue<T, FirstAbility_t, SecondAbility_t>`
- Fixed weapon (Dagger), two special abilities
- Attack: `BASE_ATTACK + 2 × DAGGER_DAMAGE`
- Both abilities chain during attack (activate → transform damage dealt) and defense (transform damage received)

### `Team` (Composition)
- Dynamically allocated array of `Character*` — owns all members via `clone()`
- Full Rule of 5 with deep copy/move
- `addMember()` checks for duplicate names before adding
- `removeMember()` searches by name, deallocates, and shifts array

### `Guild` (Aggregation)
- Dynamically allocated array of `Character*` — references members (no ownership)
- Members receive +300 max health on join, -300 on leave
- Full Rule of 5 with shallow copy semantics

## Provided Code

- `tester_1` module (test driver)
- `character` module — `Character` abstract base class with pure virtual interface
- `abilities` module — `Fireball`, `Healing` ability implementations
- `weapons` module — `Sword`, `Bow`, `Crossbow`, `Dagger` weapon implementations
- `health` module — `InfiniteHealth`, `SuperHealth` custom health types
- Character hierarchy diagram

---

*Built as part of coursework at Seneca Polytechnic — Computer Programming & Analysis*
