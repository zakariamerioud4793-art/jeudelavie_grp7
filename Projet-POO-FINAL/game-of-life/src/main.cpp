#include <memory>
#include <iostream>

#include "core/Grid.h"
#include "core/Game.h"
#include "core/Rule.h"
#include "logic/GameController.h"
#include "ui/ConsoleUI.h"
#include "ui/SFMLGameUI.h"

int main() {
    std::cout << "=== Game of Life ===" << std::endl;
    std::cout << "Grille de taille 20x40 avec cellules aleatoires" << std::endl;
    std::cout << std::endl;

    // Display mode selection menu
    int choice = 0;
    while (choice != 1 && choice != 2) {
        std::cout << "Selectionnez le mode de jeu :" << std::endl;
        std::cout << "1. Mode Console" << std::endl;
        std::cout << "2. Mode SFML (interface graphique)" << std::endl;
        std::cout << "Entrez votre choix (1 ou 2): ";
        std::cin >> choice;

        if (choice != 1 && choice != 2) {
            std::cout << "Choix invalide. Veuillez entrer 1 ou 2." << std::endl;
        }
    }

    std::cout << std::endl;

    // Create a grid and randomize
    core::Grid grid(20, 40);
    grid.randomize(4);

    // Create the game with Conway rules
    auto game = std::make_unique<core::Game>(grid, std::make_unique<core::ConwayRule>());

    // Create the appropriate UI based on user choice
    std::unique_ptr<ui::IGameUI> gameUI;
    
    if (choice == 1) {
        std::cout << "Lancement du mode Console..." << std::endl;
        gameUI = std::make_unique<ui::ConsoleUI>();
    } else {
        std::cout << "Lancement du mode SFML..." << std::endl;
        gameUI = std::make_unique<ui::SFMLGameUI>(10, "Game of Life");
    }

    // Create controller with ownership of UI and Game
    logic::GameController controller(std::move(gameUI), std::move(game));

    // Run the game loop
    controller.run();

    return 0;
}
