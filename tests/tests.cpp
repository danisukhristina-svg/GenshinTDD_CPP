
#include "Character.h"
#include "CharacterFactory.h"
#include "Battle.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <cstdio>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& message) {
    if (condition) {
        ++passed;
        std::cout << "[PASS] " << message << '\n';
    }
    else {
        ++failed;
        std::cout << "[FAIL] " << message << '\n';
    }
}

int main() {
    using nlohmann::json;

    // Character tests
    Character character;
    character.name = "Amber";
    character.vision = "Pyro";

    check(character.name == "Amber", "Character stores its name");
    check(character.vision == "Pyro", "Character stores elemental vision");

    // Weapon tests
    Weapon bow;
    bow.name = "Sharpshooter's Oath";
    bow.type = "Bow";
    bow.rarity = 3;

    character.equip(bow);

    check(character.hasWeapon, "Equipping a weapon changes equipped state");
    check(character.equippedWeapon.name == "Sharpshooter's Oath",
          "Equipped weapon is stored");

    const std::string output = character.toText();

    check(output.find("Name: Amber") != std::string::npos,
          "Character view contains name");

    check(output.find("Equipped weapon: Sharpshooter's Oath") != std::string::npos,
          "Character view contains equipped weapon");

    // JSON tests
    const json apiData = {
        {"name", "Lisa"},
        {"vision", "Electro"},
        {"weapon", "Catalyst"},
        {"nation", "Mondstadt"},
        {"rarity", "4"},
        {"description", "A librarian."},
        {"skillTalents", json::array({
            {
                {"name", "Normal Attack"},
                {"description", "Lightning."}
            }
        })}
    };

    const Character lisa = CharacterFactory::fromJson(apiData);

    check(lisa.name == "Lisa", "JSON mapper reads character name");
    check(lisa.vision == "Electro", "JSON mapper reads vision");
    check(lisa.abilities.size() == 1, "JSON mapper reads ability list");

    check(lisa.abilities[0].find("Normal Attack") != std::string::npos,
          "JSON mapper preserves ability name");

    // Battle tests
    Character amber("Amber");
    Character hilichurl("Hilichurl");

    Battle battle(amber, hilichurl);

    check(!battle.isFinished(), "New battle is not finished");

    check(battle.getStatus().find("Amber HP: 100") != std::string::npos,
          "Player starts with 100 HP");

    check(battle.getStatus().find("Hilichurl HP: 100") != std::string::npos,
          "Enemy starts with 100 HP");

    battle.attack();

    check(battle.getStatus().find("Amber HP: 86") != std::string::npos,
          "Enemy attacks player after player's turn");

    check(battle.getStatus().find("Hilichurl HP: 86") != std::string::npos,
          "Player attack deals damage");

    check(battle.getHistory().size() == 3,
          "Battle history records both attacks");

    // Battle save/load tests
    const std::string saveFile = "battle_test_save.json";

    battle.save(saveFile);

    Battle loadedBattle = Battle::load(saveFile);

    check(loadedBattle.getStatus() == battle.getStatus(),
          "Loaded battle restores HP");

    check(loadedBattle.getHistory().size() == battle.getHistory().size(),
          "Loaded battle restores history");

    std::remove(saveFile.c_str());

    // Battle victory test
    Battle winningBattle(amber, hilichurl);

    for (int i = 0; i < 8; ++i) {
        winningBattle.attack();
    }

    check(winningBattle.isFinished(),
          "Battle finishes when enemy HP reaches zero");

    check(winningBattle.getStatus().find("You win!") != std::string::npos,
          "Player wins after defeating enemy");

    std::cout << "\nTests: " << passed
              << " passed, " << failed << " failed.\n";

    return failed == 0 ? 0 : 1;
}

