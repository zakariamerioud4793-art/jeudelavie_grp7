#ifndef IGAMEUI_H
#define IGAMEUI_H

#include <string>
#include "../core/Grid.h"

namespace ui {

class IGameUI {
public:
    virtual ~IGameUI() = default;

    // Method to initialize the user interface
    virtual void initialize() = 0;

    // Method to prompt the user for input
    virtual std::string getUserInput(const std::string& prompt) = 0;

    // Method to display the game state
    virtual void displayGameState() = 0;

    // Method to prompt for mode selection
    virtual int selectMode() = 0;

    // Method to cleanup resources
    virtual void cleanup() = 0;

    // display the grid (must match controller usage)
    virtual void displayGrid(const core::Grid &grid) = 0;

    // show a short message to user
    virtual void displayMessage(const std::string &message) = 0;

    // block/wait for user input (e.g. press key to continue)
    virtual void waitForInput() = 0;
};

} // namespace ui

#endif // IGAMEUI_H