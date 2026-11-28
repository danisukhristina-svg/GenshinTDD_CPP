
#include "Battle.h"
#include <algorithm>
#include <sstream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

Battle::Battle(Character player, Character enemy)
    : player_(player), enemy_(enemy) {
    history_.push_back("Battle started: " + player_.name +
                       " vs " + enemy_.name);
}

void Battle::attack() {
    if (isFinished()) return;

    int damage = 20;

    if (player_.hasWeapon)
        damage += player_.equippedWeapon.rarity * 2;

    enemyHp_ = std::max(0, enemyHp_ - damage);

    history_.push_back(player_.name + " dealt " +
                       std::to_string(damage) + " damage.");

    if (!isFinished())
        enemyTurn();
}

void Battle::enemyTurn() {
    if (isFinished()) return;

    const int damage = 15;
    playerHp_ = std::max(0, playerHp_ - damage);

    history_.push_back(enemy_.name + " dealt " +
                       std::to_string(damage) + " damage.");
}

bool Battle::isFinished() const {
    return playerHp_ <= 0 || enemyHp_ <= 0;
}

std::string Battle::getStatus() const {
    std::ostringstream out;

    out << player_.name << " HP: " << playerHp_
        << " | " << enemy_.name << " HP: " << enemyHp_;

    if (enemyHp_ <= 0) out << "\nYou win!";
    else if (playerHp_ <= 0) out << "\nYou lose!";

    return out.str();
}

const std::vector<std::string>& Battle::getHistory() const {
    return history_;
}

void Battle::save(const std::string& filename) const {
    json data;

    data["player"] = player_.name;
    data["enemy"] = enemy_.name;
    data["playerHp"] = playerHp_;
    data["enemyHp"] = enemyHp_;
    data["history"] = history_;

    data["weapon"] = {
        {"equipped", player_.hasWeapon},
        {"name", player_.equippedWeapon.name},
        {"type", player_.equippedWeapon.type},
        {"rarity", player_.equippedWeapon.rarity}
    };

    std::ofstream file(filename);

    if (!file)
        throw std::runtime_error("Cannot save game.");

    file << data.dump(4);
}

Battle Battle::load(const std::string& filename) {
    std::ifstream file(filename);

    if (!file)
        throw std::runtime_error("Save file not found.");

    json data;
    file >> data;

    Character player(data.at("player").get<std::string>());
    Character enemy(data.at("enemy").get<std::string>());

    Battle battle(player, enemy);

    battle.playerHp_ = data.at("playerHp").get<int>();
    battle.enemyHp_ = data.at("enemyHp").get<int>();
    battle.history_ =
        data.at("history").get<std::vector<std::string>>();

    if (data.contains("weapon") &&
        data["weapon"].value("equipped", false)) {
        Weapon weapon;
        weapon.name = data["weapon"].value("name", "");
        weapon.type = data["weapon"].value("type", "");
        weapon.rarity = data["weapon"].value("rarity", 0);
        battle.player_.equip(weapon);
    }

    return battle;
}
