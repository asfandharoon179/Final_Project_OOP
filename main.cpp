#include "GameEngine.h"
#include <filesystem>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        if (argc > 0) {
            std::filesystem::path executablePath = std::filesystem::absolute(argv[0]);
            std::filesystem::current_path(executablePath.parent_path());
        }

        std::cout << "Welcome to The Locker Heist!\n";
        GameEngine& game = GameEngine::getInstance();
        game.start();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << "\n";
        std::cout << "Press Enter to exit...";
        char ch;
        while (std::cin.get(ch) && ch != '\n') {
        }
        std::cin.get();
        return 1;
    }
}
