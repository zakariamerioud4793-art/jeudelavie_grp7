#ifndef GRID_H
#define GRID_H

#include <vector>
#include <optional>
#include <string>
#include "Cell.h"
#include "Rule.h"

namespace core {

class Grid {
private:
    int rows;
    int cols;
    std::vector<std::vector<Cell>> grid;

public:
    Grid(int r, int c);
    
    int numRows() const;
    int numCols() const;

    bool isAlive(int i, int j) const;
    void setAlive(int i, int j, bool alive);
    int countAliveNeighbors(int i, int j) const;

    bool step(const Rule &rule);
    bool equals(const Grid &other) const;
    void randomize(int aliveEvery = 4);

    static std::optional<Grid> fromFile(const std::string &path);
    bool writeToFile(const std::string &path) const;
};

} // namespace core

#endif // GRID_H