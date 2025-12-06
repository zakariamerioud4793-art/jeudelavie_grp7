#ifndef CELL_H
#define CELL_H

#include "CellState.h"

namespace core {

class Cell {
private:
    CellState* state;

public:
    Cell(CellState* initialState);
    ~Cell();
    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    Cell(Cell&& other) noexcept;
    Cell& operator=(Cell&& other) noexcept;

    bool isAlive() const;
    void setState(CellState* newState);
    CellState* getState() const;
};

} // namespace core

#endif // CELL_H