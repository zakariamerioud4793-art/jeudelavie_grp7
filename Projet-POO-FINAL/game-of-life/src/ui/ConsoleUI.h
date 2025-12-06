#ifndef CONSOLEUI_H
#define CONSOLEUI_H

#include "IGameUI.h"
#include <string>

namespace ui {

class ConsoleUI : public IGameUI {
public:
    ConsoleUI() = default;

    void initialize() override;
    std::string getUserInput(const std::string& prompt) override;
    void displayGameState() override;
    int selectMode() override;
    void cleanup() override;
    void displayGrid(const core::Grid& grid) override;
    void displayMessage(const std::string& message) override;
    void waitForInput() override;
};

} // namespace ui

#endif // CONSOLEUI_H