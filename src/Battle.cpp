#include "Battle.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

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

        return static_cast<int>(
            std::round(afterArmor * (1.0 - resistance / 100.0))
        );
    }

    json characterToJson(const Character& c) {
        json data;

        data["name"] = c.name;
        data["vision"] = c.vision;
        data["weaponType"] = c.weaponType;
        data["nation"] = c.nation;
        data["affiliation"] = c.affiliation;
        data["rarity"] = c.rarity;
        data["constellation"] = c.constellation;
        data["birthday"] = c.birthday;
        data["description"] = c.description;
        data["abilities"] = c.abilities;

        data["health"] = c.health;
        data["damage"] = c.damage;
        data["armor"] = c.armor;
        data["resist"] = c.resist;

        data["hasWeapon"] = c.hasWeapon;

        data["weapon"] = {
            {"name", c.equippedWeapon.name},
            {"type", c.equippedWeapon.type},
            {"rarity", c.equippedWeapon.rarity},
            {"baseAttack", c.equippedWeapon.baseAttack},
            {"subStat", c.equippedWeapon.subStat},
            {"passiveName", c.equippedWeapon.passiveName},
            {"passiveDescription", c.equippedWeapon.passiveDescription}
        };

        return data;
    }

    Character characterFromJson(const json& data) {
        Character c(data.value("name", "Unknown"));

        c.vision = data.value("vision", "");
        c.weaponType = data.value("weaponType", "");
        c.nation = data.value("nation", "");
        c.affiliation = data.value("affiliation", "");
        c.rarity = data.value("rarity", "");
        c.constellation = data.value("constellation", "");
        c.birthday = data.value("birthday", "");
        c.description = data.value("description", "");

        c.abilities = data.value(
            "abilities", std::vector<std::string>{}
        );

        c.health = data.value("health", 100);
        c.damage = data.value("damage", 20);
        c.armor = data.value("armor", 5);
        c.resist = data.value("resist", 10.0);

        if (data.value("hasWeapon", false) && data.contains("weapon")) {
            const auto& w = data["weapon"];

            Weapon weapon;
            weapon.name = w.value("name", "");
            weapon.type = w.value("type", "");
            weapon.rarity = w.value("rarity", 0);
            weapon.baseAttack = w.value("baseAttack", 0);
            weapon.subStat = w.value("subStat", "");
            weapon.passiveName = w.value("passiveName", "");
            weapon.passiveDescription =
                w.value("passiveDescription", "");

            c.equip(weapon);
        }

        return c;
    }
}

Battle::Battle(Character player, Character enemy)
    : player_(player), enemy_(enemy) {
    playerHp_ = std::max(1, player_.health);
    enemyHp_ = std::max(1, enemy_.health);

    history_.push_back(
        "Battle started: " + player_.name + " vs " + enemy_.name
    );
}

void Battle::attack() {
    if (isFinished()) return;

    int damage = calculateDamage(player_, enemy_);
    enemyHp_ = std::max(0, enemyHp_ - damage);

    history_.push_back(
        player_.name + " dealt " + std::to_string(damage) + " damage."
    );

    if (!isFinished()) {
        enemyTurn();
    }
}

void Battle::enemyTurn() {
    if (isFinished()) return;

    int damage = calculateDamage(enemy_, player_);
    playerHp_ = std::max(0, playerHp_ - damage);

    history_.push_back(
        enemy_.name + " dealt " + std::to_string(damage) + " damage."
    );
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

const Character& Battle::getPlayerCharacter() const {
    return player_;
}

void Battle::save(const std::string& filename) const {
    json data;

    data["player"] = characterToJson(player_);
    data["enemy"] = characterToJson(enemy_);
    data["playerHp"] = playerHp_;
    data["enemyHp"] = enemyHp_;
    data["history"] = history_;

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

    Character player = characterFromJson(data.at("player"));
    Character enemy = characterFromJson(data.at("enemy"));

    Battle battle(player, enemy);

    battle.playerHp_ = data.value("playerHp", 100);
    battle.enemyHp_ = data.value("enemyHp", 100);

    battle.history_ = data.value(
        "history", std::vector<std::string>{}
    );

    return battle;
}
