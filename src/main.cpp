#include "CommandProcessor.h"
#include <iostream>

int main() {
    try {
        CommandProcessor app;
        app.run(std::cin, std::cout);
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
