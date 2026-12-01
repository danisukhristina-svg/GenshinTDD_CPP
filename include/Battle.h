#pragma once

#include "Character.h"
#include <string>
#include <vector>

class Battle {
public:
    Battle(Character player, Character enemy);

    void attack();
    void enemyTurn();
    bool isFinished() const;
    std::string getStatus() const;
    const std::vector<std::string>& getHistory() const;

    const Character& getPlayerCharacter() const;

    void save(const std::string& filename) const;
    static Battle load(const std::string& filename);

private:
    Character player_;
    Character enemy_;

    int playerHp_ = 100;
    int enemyHp_ = 100;

    std::vector<std::string> history_;
};
