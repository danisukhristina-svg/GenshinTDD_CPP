#pragma once

#include "ApiClient.h"
#include "Character.h"
#include "Battle.h"

#include <iosfwd>
#include <memory>

class CommandProcessor {
public:
    explicit CommandProcessor(ApiClient client = ApiClient());

    void run(std::istream& input, std::ostream& output);

private:
    ApiClient api_;
    bool hasCharacter_ = false;
    Character character_;
    std::unique_ptr<Battle> battle_;

    void printHelp(std::ostream& output) const;
};