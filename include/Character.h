#pragma once

#include <string>
#include <vector>
#include "Weapon.h"

class Character {
public:
    std::string name;
    std::string vision;
    std::string weaponType;
    std::string nation;
    std::string affiliation;
    std::string rarity;
    std::string constellation;
    std::string birthday;
    std::string description;

    std::vector<std::string> abilities;

    Weapon equippedWeapon;
    bool hasWeapon = false;

    // Battle statistics
    int health = 100;
    int damage = 20;
    int armor = 5;
    double resist = 10.0;

    Character() = default;

    explicit Character(const std::string& characterName)
        : name(characterName) {}

    void equip(const Weapon& weapon);

    std::string toText() const;
};
