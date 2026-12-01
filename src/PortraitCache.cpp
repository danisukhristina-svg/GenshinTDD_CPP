#include "PortraitCache.h"

#include <cpr/cpr.h>
#include <fstream>
#include <cctype>

PortraitCache::PortraitCache(const std::string& directory)
    : directory_(directory) {
    std::filesystem::create_directories(directory_);
}

std::string PortraitCache::makeFileName(const std::string& name) {
    std::string result;

    for (unsigned char c : name) {
        if (std::isalnum(c)) {
            result += static_cast<char>(std::tolower(c));
        }
        else if (c == ' ' || c == '-' || c == '_') {
            if (!result.empty() && result.back() != '-') {
                result += '-';
            }
        }
    }

    while (!result.empty() && result.back() == '-') {
        result.pop_back();
    }

    return result;
}

std::string PortraitCache::getPath(
    const std::string& characterName
) const {
    return (directory_ / (makeFileName(characterName) + ".png"))
        .string();
}

bool PortraitCache::exists(
    const std::string& characterName
) const {
    return std::filesystem::exists(getPath(characterName));
}

bool PortraitCache::download(
    const std::string& characterName,
    const std::string& imageUrl
) const {
    try {
        auto response = cpr::Get(
            cpr::Url{imageUrl},
            cpr::Timeout{15000}
        );

        if (response.error || response.status_code != 200 ||
            response.text.empty()) {
            return false;
        }

        std::ofstream file(
            getPath(characterName),
            std::ios::binary
        );

        if (!file) {
            return false;
        }

        file.write(
            response.text.data(),
            static_cast<std::streamsize>(response.text.size())
        );

        return file.good();
    }
    catch (...) {
        return false;
    }
}
