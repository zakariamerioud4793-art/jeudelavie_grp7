#ifndef MODESELECTOR_H
#define MODESELECTOR_H

#include <iostream>
#include <memory>
#include "IGameUI.h"

class ModeSelector {
public:
    enum class Mode {
        Console,
        SFML
    };

    Mode selectMode() {
        int choice;
        std::cout << "Select Game Mode:\n";
        std::cout << "1. Console Mode\n";
        std::cout << "2. SFML Mode\n";
        std::cout << "Enter your choice (1 or 2): ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                return Mode::Console;
            case 2:
                return Mode::SFML;
            default:
                std::cout << "Invalid choice. Defaulting to Console Mode.\n";
                return Mode::Console;
        }
    }
};

#endif // MODESELECTOR_H