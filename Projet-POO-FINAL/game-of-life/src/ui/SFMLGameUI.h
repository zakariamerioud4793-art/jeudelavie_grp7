#ifndef SFMLGAMEUI_H
#define SFMLGAMEUI_H

#include "IGameUI.h"
#include <SFML/Graphics.hpp> // requires SFML includePath configured
#include <memory>
#include <string>
#include "../core/Grid.h"
#include "../logic/GameController.h"

namespace ui {

class SFMLGameUI : public IGameUI {
public:
    SFMLGameUI(int cellSize, const std::string& title);
    ~SFMLGameUI();

    // Run a dedicated SFML loop that interacts with the controller
    void run(logic::GameController &controller);

    // Minimal implementations of IGameUI (so it can also be used polymorphically)
    void initialize() override;
    std::string getUserInput(const std::string& prompt) override;
    void displayGameState() override;
    int selectMode() override;
    void cleanup() override;
    void displayGrid(const core::Grid& grid) override;
    void displayMessage(const std::string& message) override;
    void waitForInput() override;

private:
    sf::RenderWindow window;
    int cellSize;
    std::string title;

    void drawGrid(const core::Grid& grid);
};

} // namespace ui

#endif // SFMLGAMEUI_H