
#pragma once

#include "Character.h"
#include "Weapon.h"
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

class ApiClient {
public:
    explicit ApiClient(std::string baseUrl = "https://genshin.jmp.blue");

    std::vector<std::string> getCharacterNames() const;
    std::vector<std::string> getWeaponNames() const;

    std::vector<Character> getCharacters() const;
    std::vector<Weapon> getWeapons() const;

    Character getCharacter(const std::string& name) const;
    Weapon getWeapon(const std::string& name) const;

private:
    std::string baseUrl_;

    nlohmann::json getJson(const std::string& path) const;
    static std::string encodePath(const std::string& value);
};
