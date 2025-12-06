#ifndef GAME_H
#define GAME_H

#include "Grid.h"
#include "Rule.h"
#include <memory>

namespace core {

class Game {
private:
    Grid grid;
    std::unique_ptr<Rule> rule;

public:
    Game(Grid g, std::unique_ptr<Rule> r);
    
    Grid& getGrid();
    const Grid& getGrid() const;

    bool step();
};

} // namespace core

#endif // GAME_H