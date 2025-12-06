#include "Game.h"

using namespace core;

Game::Game(Grid g, std::unique_ptr<Rule> r) : grid(std::move(g)), rule(std::move(r)) {}

Grid& Game::getGrid() { return grid; }

const Grid& Game::getGrid() const { return grid; }

bool Game::step() {
    if (!rule) return false;
    return grid.step(*rule);
}
