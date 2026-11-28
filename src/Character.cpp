
#include "Character.h"
#include <sstream>

void Character::equip(const Weapon& weapon) {
    equippedWeapon = weapon;
    hasWeapon = true;
}

std::string Character::toText() const {
    std::ostringstream out;

    out << "========== CHARACTER ==========\n";
    out << "Name: " << name << '\n';
    out << "Vision: " << (vision.empty() ? "Unknown" : vision) << '\n';
    out << "Weapon type: " << (weaponType.empty() ? "Unknown" : weaponType) << '\n';
    out << "Nation: " << (nation.empty() ? "Unknown" : nation) << '\n';
    out << "Affiliation: " << (affiliation.empty() ? "Unknown" : affiliation) << '\n';
    out << "Rarity: " << (rarity.empty() ? "Unknown" : rarity) << '\n';
    out << "Constellation: " << (constellation.empty() ? "Unknown" : constellation) << '\n';
    out << "Birthday: " << (birthday.empty() ? "Unknown" : birthday) << '\n';
    out << "Description: " << (description.empty() ? "No description" : description) << '\n';

    out << "Abilities:\n";

    if (abilities.empty()) {
        out << "  - No ability data\n";
    }

    for (const auto& ability : abilities) {
        out << "  - " << ability << '\n';
    }

    if (hasWeapon) {
        out << "Equipped weapon: " << equippedWeapon.name
            << " (" << equippedWeapon.type << ", "
            << equippedWeapon.rarity << " stars)\n";
    }
    else {
        out << "Equipped weapon: None\n";
    }

    out << "===============================\n";

    return out.str();
}
