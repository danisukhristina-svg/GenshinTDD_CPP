#include "Battle.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

namespace {
    int calculateDamage(const Character& attacker,
                        const Character& defender) {
        int attackPower = attacker.damage;

        if (attacker.hasWeapon) {
            attackPower += attacker.equippedWeapon.rarity * 2;
        }

        int afterArmor = std::max(0, attackPower - defender.armor);

        double resistance = std::clamp(defender.resist, 0.0, 100.0);

        double finalDamage =
            afterArmor * (1.0 - resistance / 100.0);

        return static_cast<int>(std::round(finalDamage));
    }

    void saveStats(json& data, const Character& character) {
        data["health"] = character.health;
        data["damage"] = character.damage;
        data["armor"] = character.armor;
        data["resist"] = character.resist;
    }

    void loadStats(const json& data, Character& character) {
        character.health = data.value("health", 100);
        character.damage = data.value("damage", 20);
        character.armor = data.value("armor", 5);
        character.resist = data.value("resist", 10.0);
    }
}

Battle::Battle(Character player, Character enemy)
    : player_(player), enemy_(enemy) {
    playerHp_ = std::max(1, player_.health);
    enemyHp_ = std::max(1, enemy_.health);

    history_.push_back("Battle started: " + player_.name +
                       " vs " + enemy_.name);
}

void Battle::attack() {
    if (isFinished()) return;

    int damage = calculateDamage(player_, enemy_);

    enemyHp_ = std::max(0, enemyHp_ - damage);

    history_.push_back(player_.name + " dealt " +
                       std::to_string(damage) + " damage.");

    if (!isFinished()) {
        enemyTurn();
    }
}

void Battle::enemyTurn() {
    if (isFinished()) return;

    int damage = calculateDamage(enemy_, player_);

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

    saveStats(data["playerStats"], player_);
    saveStats(data["enemyStats"], enemy_);

    data["weapon"] = {
        {"equipped", player_.hasWeapon},
        {"name", player_.equippedWeapon.name},
        {"type", player_.equippedWeapon.type},
        {"rarity", player_.equippedWeapon.rarity},
        {"baseAttack", player_.equippedWeapon.baseAttack},
        {"subStat", player_.equippedWeapon.subStat},
        {"passiveName", player_.equippedWeapon.passiveName},
        {"passiveDescription", player_.equippedWeapon.passiveDescription}
    };

    std::ofstream file(filename);

    if (!file) {
        throw std::runtime_error("Cannot save game.");
    }

    file << data.dump(4);
}

Battle Battle::load(const std::string& filename) {
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Save file not found.");
    }

    json data;
    file >> data;

    Character player(data.at("player").get<std::string>());
    Character enemy(data.at("enemy").get<std::string>());

    if (data.contains("playerStats")) {
        loadStats(data["playerStats"], player);
    }

    if (data.contains("enemyStats")) {
        loadStats(data["enemyStats"], enemy);
    }

    if (data.contains("weapon") &&
        data["weapon"].value("equipped", false)) {
        Weapon weapon;

        weapon.name = data["weapon"].value("name", "");
        weapon.type = data["weapon"].value("type", "");
        weapon.rarity = data["weapon"].value("rarity", 0);
        weapon.baseAttack = data["weapon"].value("baseAttack", 0);
        weapon.subStat = data["weapon"].value("subStat", "");
        weapon.passiveName = data["weapon"].value("passiveName", "");
        weapon.passiveDescription =
            data["weapon"].value("passiveDescription", "");

        player.equip(weapon);
    }

    Battle battle(player, enemy);

    battle.playerHp_ = data.at("playerHp").get<int>();
    battle.enemyHp_ = data.at("enemyHp").get<int>();
    battle.history_ =
        data.at("history").get<std::vector<std::string>>();

    return battle;
}
