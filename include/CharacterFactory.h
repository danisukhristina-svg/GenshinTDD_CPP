#pragma once
#include "Character.h"
#include <nlohmann/json.hpp>

class CharacterFactory {
public:
    static Character fromJson(const nlohmann::json& data);
};
