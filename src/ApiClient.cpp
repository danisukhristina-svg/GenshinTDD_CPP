
#include "ApiClient.h"

#include <cpr/cpr.h>
#include <stdexcept>
#include <string>
#include <utility>

ApiClient::ApiClient(std::string baseUrl)
    : baseUrl_(std::move(baseUrl)) {
}

std::string ApiClient::encodePath(const std::string& value) {
    std::string result;

    for (unsigned char c : value) {
        if ((c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            result += static_cast<char>(c);
        }
        else if (c == ' ') {
            result += "%20";
        }
        else {
            const char hex[] = "0123456789ABCDEF";
            result += '%';
            result += hex[c >> 4];
            result += hex[c & 15];
        }
    }

    return result;
}

nlohmann::json ApiClient::getJson(const std::string& path) const {
    auto response = cpr::Get(
        cpr::Url{baseUrl_ + path},
        cpr::Header{
            {"Accept", "application/json"},
            {"User-Agent", "GenshinTDD_CPP"}
        },
        cpr::Timeout{10000}
    );

    if (response.error) {
        throw std::runtime_error(
            "Network error: " + response.error.message
        );
    }

    if (response.status_code != 200) {
        throw std::runtime_error(
            "API returned HTTP status " +
            std::to_string(response.status_code)
        );
    }

    try {
        return nlohmann::json::parse(response.text);
    }
    catch (const nlohmann::json::exception& e) {
        throw std::runtime_error(
            std::string("Invalid JSON response: ") + e.what()
        );
    }
}

std::vector<std::string> ApiClient::getCharacterNames() const {
    auto data = getJson("/characters");

    std::vector<std::string> names;

    if (data.is_array()) {
        for (const auto& value : data) {
            if (value.is_string()) {
                names.push_back(value.get<std::string>());
            }
        }
    }
    else if (data.is_object()) {
        for (auto it = data.begin(); it != data.end(); ++it) {
            names.push_back(it.key());
        }
    }

    return names;
}

std::vector<std::string> ApiClient::getWeaponNames() const {
    auto data = getJson("/weapons");

    std::vector<std::string> names;

    if (data.is_array()) {
        for (const auto& value : data) {
            if (value.is_string()) {
                names.push_back(value.get<std::string>());
            }
        }
    }
    else if (data.is_object()) {
        for (auto it = data.begin(); it != data.end(); ++it) {
            names.push_back(it.key());
        }
    }

    return names;
}

std::vector<Character> ApiClient::getCharacters() const {
    auto data = getJson("/characters");

    std::vector<Character> characters;

    if (!data.is_object()) {
        return characters;
    }

    for (auto it = data.begin(); it != data.end(); ++it) {
        const std::string name = it.key();
        const auto& value = it.value();

        if (!value.is_object()) {
            continue;
        }

        Character character;
        character.name = name;

        if (value.contains("vision") && value["vision"].is_string())
            character.vision = value["vision"].get<std::string>();

        if (value.contains("weapon") && value["weapon"].is_string())
            character.weaponType = value["weapon"].get<std::string>();

        if (value.contains("nation") && value["nation"].is_string())
            character.nation = value["nation"].get<std::string>();

        if (value.contains("affiliation") && value["affiliation"].is_string())
            character.affiliation = value["affiliation"].get<std::string>();

        if (value.contains("rarity") && value["rarity"].is_number())
            character.rarity = std::to_string(value["rarity"].get<int>());

        if (value.contains("constellation") && value["constellation"].is_string())
            character.constellation = value["constellation"].get<std::string>();

        if (value.contains("birthday") && value["birthday"].is_string())
            character.birthday = value["birthday"].get<std::string>();

        if (value.contains("description") && value["description"].is_string())
            character.description = value["description"].get<std::string>();

        characters.push_back(character);
    }

    return characters;
}

std::vector<Weapon> ApiClient::getWeapons() const {
    auto data = getJson("/weapons");

    std::vector<Weapon> weapons;

    if (!data.is_object()) {
        return weapons;
    }

    for (auto it = data.begin(); it != data.end(); ++it) {
        const std::string name = it.key();
        const auto& value = it.value();

        if (!value.is_object()) {
            continue;
        }

        Weapon weapon;
        weapon.name = name;

        if (value.contains("type") && value["type"].is_string())
            weapon.type = value["type"].get<std::string>();

        if (value.contains("rarity") && value["rarity"].is_number())
            weapon.rarity = value["rarity"].get<int>();

        if (value.contains("baseAttack") && value["baseAttack"].is_number())
            weapon.baseAttack = value["baseAttack"].get<int>();

        if (value.contains("subStat") && value["subStat"].is_string())
            weapon.subStat = value["subStat"].get<std::string>();

        if (value.contains("passiveName") && value["passiveName"].is_string())
            weapon.passiveName = value["passiveName"].get<std::string>();

        if (value.contains("passiveDesc") && value["passiveDesc"].is_string())
            weapon.passiveDescription = value["passiveDesc"].get<std::string>();

        weapons.push_back(weapon);
    }

    return weapons;
}

Character ApiClient::getCharacter(const std::string& name) const {
    auto data = getJson("/characters/" + encodePath(name));

    Character character;
    character.name = name;

    if (data.contains("name") && data["name"].is_string())
        character.name = data["name"].get<std::string>();

    if (data.contains("vision") && data["vision"].is_string())
        character.vision = data["vision"].get<std::string>();

    if (data.contains("weapon") && data["weapon"].is_string())
        character.weaponType = data["weapon"].get<std::string>();

    if (data.contains("nation") && data["nation"].is_string())
        character.nation = data["nation"].get<std::string>();

    if (data.contains("affiliation") && data["affiliation"].is_string())
        character.affiliation = data["affiliation"].get<std::string>();

    if (data.contains("rarity") && data["rarity"].is_number())
        character.rarity = std::to_string(data["rarity"].get<int>());

    if (data.contains("constellation") && data["constellation"].is_string())
        character.constellation = data["constellation"].get<std::string>();

    if (data.contains("birthday") && data["birthday"].is_string())
        character.birthday = data["birthday"].get<std::string>();

    if (data.contains("description") && data["description"].is_string())
        character.description = data["description"].get<std::string>();

    return character;
}

Weapon ApiClient::getWeapon(const std::string& name) const {
    auto data = getJson("/weapons/" + encodePath(name));

    Weapon weapon;
    weapon.name = name;

    if (data.contains("name") && data["name"].is_string())
        weapon.name = data["name"].get<std::string>();

    if (data.contains("type") && data["type"].is_string())
        weapon.type = data["type"].get<std::string>();

    if (data.contains("rarity") && data["rarity"].is_number())
        weapon.rarity = data["rarity"].get<int>();

    if (data.contains("baseAttack") && data["baseAttack"].is_number())
        weapon.baseAttack = data["baseAttack"].get<int>();

    if (data.contains("subStat") && data["subStat"].is_string())
        weapon.subStat = data["subStat"].get<std::string>();

    if (data.contains("passiveName") && data["passiveName"].is_string())
        weapon.passiveName = data["passiveName"].get<std::string>();

    if (data.contains("passiveDesc") && data["passiveDesc"].is_string())
        weapon.passiveDescription = data["passiveDesc"].get<std::string>();

    return weapon;
}
