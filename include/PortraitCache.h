#pragma once

#include <string>
#include <filesystem>

class PortraitCache {
public:
    explicit PortraitCache(
        const std::string& directory = "resources/portraits"
    );

    std::string getPath(const std::string& characterName) const;
    bool exists(const std::string& characterName) const;
    bool download(
        const std::string& characterName,
        const std::string& imageUrl
    ) const;

private:
    std::filesystem::path directory_;

    static std::string makeFileName(const std::string& name);
};
