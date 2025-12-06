#include "GameController.h"
#include "../ui/IGameUI.h"
#include "../ui/SFMLGameUI.h"
#include "../core/Game.h"
#include "../core/Grid.h"
#include "../core/Rule.h"
#include "../utils/FileManager.h"
#include <utility>
#include <iostream>
#include <string>

namespace logic {

GameController::GameController(std::unique_ptr<ui::IGameUI> ui, std::unique_ptr<core::Game> game)
    : ui(std::move(ui)), game(std::move(game)) {}

void GameController::run() {
    if (!this->ui || !this->game) return;

    // If the UI is SFML, let the SFML UI take control of the main loop
    // so it can poll events and render continuously.
    if (auto sfmlUI = dynamic_cast<ui::SFMLGameUI*>(this->ui.get())) {
        sfmlUI->run(*this);
        return;
    }

    int iteration = 0;
    int maxIterations = 100; // Limit iterations to avoid infinite loops
    bool continueGame = true;

    while (continueGame && iteration < maxIterations) {
        this->ui->displayGrid(this->game->getGrid());
        std::cout << "Iteration: " << iteration << " (press 'q' to quit, any other key to continue)\n";
        
        std::string input;
        std::getline(std::cin, input);
        
        if (input == "q" || input == "Q") {
            continueGame = false;
            break;
        }
        
        if (!this->game->step()) {
            this->ui->displayMessage("The game has stabilized (no more changes).");
            continueGame = false;
            break;
        }
        
        iteration++;
    }

    if (iteration >= maxIterations) {
        this->ui->displayMessage("Maximum iterations reached (100).");
    }
    this->ui->displayMessage("Game ended.");
}

void GameController::step() {
    if (this->game) {
        this->game->step();
    }
}

void GameController::reset() {
    if (!this->game) return;
    int rows = this->game->getGrid().numRows();
    int cols = this->game->getGrid().numCols();
    this->game = std::make_unique<core::Game>(
        core::Grid(rows, cols),
        std::make_unique<core::ConwayRule>()
    );
}

void GameController::loadGameFromFile(const std::string& path) {
    auto gridOpt = FileManager::loadGridFromFile(path);
    if (gridOpt) {
        this->game = std::make_unique<core::Game>(
            std::move(*gridOpt),
            std::make_unique<core::ConwayRule>()
        );
        if (this->ui) this->ui->displayMessage("Game loaded successfully.");
    } else {
        if (this->ui) this->ui->displayMessage("Failed to load game from file.");
    }
}

void GameController::saveGameToFile(const std::string& path) {
    if (!this->game) {
        if (this->ui) this->ui->displayMessage("No game to save.");
        return;
    }
    if (FileManager::saveGridToFile(path, this->game->getGrid())) {
        if (this->ui) this->ui->displayMessage("Game saved successfully.");
    } else {
        if (this->ui) this->ui->displayMessage("Failed to save game to file.");
    }
}

core::Game& GameController::getGame() {
    return *this->game;
}

} // namespace logic