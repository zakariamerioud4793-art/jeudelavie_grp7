#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <memory>
#include <string>
#include "../ui/IGameUI.h"
#include "../core/Game.h"

namespace logic {

class GameController {
public:
	// constructor matching implementation
	GameController(std::unique_ptr<ui::IGameUI> ui, std::unique_ptr<core::Game> game);

	// main loop
	void run();

	// single step (void per diagnostics)
	void step();

	void reset();

	// file IO helpers
	void loadGameFromFile(const std::string& path);
	void saveGameToFile(const std::string& path);

	// access to underlying game
	core::Game& getGame();

private:
	// store ownership as unique_ptr to match implementation
	std::unique_ptr<ui::IGameUI> ui;
	std::unique_ptr<core::Game> game;
};

} // namespace logic

#endif // GAMECONTROLLER_H