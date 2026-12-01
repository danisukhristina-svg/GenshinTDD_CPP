#include "CommandProcessor.h"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <utility>
#include <fstream>

CommandProcessor::CommandProcessor(ApiClient client)
    : api_(std::move(client)) {}

void CommandProcessor::printHelp(std::ostream& out) const {
    out << "Commands:\n"
        << "  characters              - list characters from API\n"
        << "  weapons                 - list weapons from API\n"
        << "  create <character name> - create local character\n"
        << "  equip <character> | <weapon> - equip weapon\n"
        << "  show                    - show current character\n"
        << "  battle <enemy name>     - start battle\n"
        << "  attack                  - attack enemy\n"
        << "  status                  - show battle status\n"
        << "  history                 - show battle history\n"
        << "  save                    - save game\n"
        << "  load                    - load game\n"
        << "  help                    - show this help\n"
        << "  exit                    - close program\n";
}

void CommandProcessor::run(std::istream& input, std::ostream& output) {
    output << "Genshin Impact database (TDD / C++). Type 'help'.\n";

    // Automatically load the previous save.
    std::ifstream saveFile("save.json");

    if (saveFile.good()) {
        saveFile.close();

        try {
            battle_ = std::make_unique<Battle>(
                Battle::load("save.json")
            );

            character_ = battle_->getPlayerCharacter();
            hasCharacter_ = true;

            output << "Previous game loaded automatically.\n";
            output << battle_->getStatus() << '\n';
        }
        catch (const std::exception& e) {
            output << "Could not load previous save: "
                   << e.what() << '\n';
        }
    }

    std::string line;

    while (output << "> " && std::getline(input, line)) {
        if (line == "exit") break;

        if (line == "help") {
            printHelp(output);
            continue;
        }

        try {
            if (line == "characters") {
                try {
                    for (const auto& name : api_.getCharacterNames())
                        output << "- " << name << '\n';
                }
                catch (const std::exception&) {
                    output << "API unavailable. Local character list:\n";
                    output << "- Amber\n- Kaeya\n- Lisa\n- Barbara\n";
                    output << "- Xiangling\n- Noelle\n- Fischl\n";
                    output << "- Bennett\n- Xingqiu\n- Sucrose\n";
                }
            }
            else if (line == "weapons") {
                for (const auto& name : api_.getWeaponNames())
                    output << "- " << name << '\n';
            }
            else if (line.rfind("create ", 0) == 0) {
                std::string name = line.substr(7);

                if (name.empty()) {
                    output << "Enter character name.\n";
                    continue;
                }

                character_ = Character(name);
                hasCharacter_ = true;
                battle_.reset();

                output << "Character created: "
                       << character_.name << '\n';
            }
            else if (line.rfind("equip ", 0) == 0) {
                if (!hasCharacter_) {
                    output << "Create a character first.\n";
                    continue;
                }

                const auto separator = line.find('|');

                if (separator == std::string::npos) {
                    output << "Format: equip <character> | <weapon>\n";
                    continue;
                }

                auto trim = [](std::string value) {
                    const auto first = value.find_first_not_of(" \t");
                    if (first == std::string::npos)
                        return std::string();

                    const auto last = value.find_last_not_of(" \t");
                    return value.substr(first, last - first + 1);
                };

                std::string requestedCharacter =
                    trim(line.substr(6, separator - 6));
                std::string weaponName =
                    trim(line.substr(separator + 1));

                if (requestedCharacter != character_.name) {
                    output << "That is not the current character.\n";
                    continue;
                }

                if (weaponName.empty()) {
                    output << "Enter weapon name.\n";
                    continue;
                }

                Weapon weapon;

                try {
                    weapon = api_.getWeapon(weaponName);
                    output << "Weapon data loaded from API.\n";
                }
                catch (const std::exception&) {
                    weapon.name = weaponName;
                    output << "API unavailable. Using local weapon data.\n";
                }

                character_.equip(weapon);
                output << "Weapon equipped: " << weapon.name << '\n';
            }
            else if (line.rfind("battle ", 0) == 0) {
                if (!hasCharacter_) {
                    output << "Create a character first.\n";
                    continue;
                }

                std::string enemyName = line.substr(7);

                if (enemyName.empty()) {
                    output << "Enter enemy name.\n";
                    continue;
                }

                Character enemy(enemyName);
                battle_ = std::make_unique<Battle>(character_, enemy);

                output << "Battle started against "
                       << enemyName << "!\n";
                output << battle_->getStatus() << '\n';
            }
            else if (line == "attack") {
                if (!battle_) {
                    output << "Start a battle first.\n";
                    continue;
                }

                if (battle_->isFinished()) {
                    output << "Battle is already finished.\n";
                    continue;
                }

                battle_->attack();
                output << battle_->getStatus() << '\n';
            }
            else if (line == "status") {
                if (!battle_) {
                    output << "No active battle.\n";
                    continue;
                }

                output << battle_->getStatus() << '\n';
            }
            else if (line == "history") {
                if (!battle_) {
                    output << "No battle history.\n";
                    continue;
                }

                for (const auto& entry : battle_->getHistory())
                    output << "- " << entry << '\n';
            }
            else if (line == "save") {
                if (!battle_) {
                    output << "No battle to save.\n";
                    continue;
                }

                battle_->save("save.json");
                output << "Game saved to save.json.\n";
            }
            else if (line == "load") {
                battle_ = std::make_unique<Battle>(
                    Battle::load("save.json")
                );

                character_ = battle_->getPlayerCharacter();
                hasCharacter_ = true;

                output << "Game loaded successfully.\n";
                output << battle_->getStatus() << '\n';
            }
            else if (line == "show") {
                if (!hasCharacter_)
                    output << "No character created.\n";
                else
                    output << character_.toText();
            }
            else {
                output << "Unknown command. Type 'help'.\n";
            }
        }
        catch (const std::exception& e) {
            output << "Error: " << e.what() << '\n';
        }
    }
}

