#include "ConsoleUI.h"
#include <iostream>
#include <limits>

namespace ui {

void ConsoleUI::initialize() {
    std::cout << "Console UI initialized." << std::endl;
}

std::string ConsoleUI::getUserInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void ConsoleUI::displayGameState() {
    std::cout << "Displaying game state (console)." << std::endl;
}

int ConsoleUI::selectMode() {
    std::cout << "Select mode: 1) Console 2) SFML" << std::endl;
    int mode = 1;
    std::cin >> mode;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return mode;
}

void ConsoleUI::cleanup() {
    std::cout << "Cleaning up console UI." << std::endl;
}

void ConsoleUI::displayGrid(const core::Grid& grid) {
    for (int i = 0; i < grid.numRows(); ++i) {
        for (int j = 0; j < grid.numCols(); ++j) {
            std::cout << (grid.isAlive(i, j) ? '1' : '0') << ' ';
        }
        std::cout << '\n';
    }
}

void ConsoleUI::displayMessage(const std::string& message) {
    std::cout << message << std::endl;
}

void ConsoleUI::waitForInput() {
    std::cout << "Press Enter to continue..." << std::endl;
    std::cin.get();
}

} // namespace ui