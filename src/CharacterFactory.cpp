#include "CharacterFactory.h"

namespace {
std::string valueOrEmpty(const nlohmann::json& j, const char* key) {
    if (!j.contains(key) || j[key].is_null()) return "";
    if (j[key].is_string()) return j[key].get<std::string>();
    if (j[key].is_number()) return j[key].dump();
    return "";
}
}

Character CharacterFactory::fromJson(const nlohmann::json& data) {
    Character c;
    c.name = valueOrEmpty(data, "name");
    c.vision = valueOrEmpty(data, "vision");
    c.weaponType = valueOrEmpty(data, "weapon");
    c.nation = valueOrEmpty(data, "nation");
    c.affiliation = valueOrEmpty(data, "affiliation");
    c.rarity = valueOrEmpty(data, "rarity");
    c.constellation = valueOrEmpty(data, "constellation");
    c.birthday = valueOrEmpty(data, "birthday");
    c.description = valueOrEmpty(data, "description");

    if (data.contains("skillTalents") && data["skillTalents"].is_array()) {
        for (const auto& skill : data["skillTalents"]) {
            if (skill.is_object()) {
                const auto name = valueOrEmpty(skill, "name");
                const auto description = valueOrEmpty(skill, "description");
                c.abilities.push_back(name.empty() ? description :
                    (description.empty() ? name : name + ": " + description));
            }
        }
    }
    if (data.contains("passiveTalents") && data["passiveTalents"].is_array()) {
        for (const auto& skill : data["passiveTalents"]) {
            if (skill.is_object()) {
                const auto name = valueOrEmpty(skill, "name");
                const auto description = valueOrEmpty(skill, "description");
                c.abilities.push_back(name.empty() ? description :
                    (description.empty() ? name : name + ": " + description));
            }
        }
    }
    return c;
}
