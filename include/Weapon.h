
#pragma once
#include <string>

struct Weapon {
    std::string name;
    std::string type;
    int rarity = 0;
    int baseAttack = 0;
    std::string subStat;
    std::string passiveName;
    std::string passiveDescription;
};
