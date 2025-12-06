#include "Cell.h"
#include "CellState.h"

using namespace core;

Cell::Cell(CellState* initialState) : state(initialState) {}

Cell::~Cell() {
    delete state;
}

Cell::Cell(const Cell& other) {
    if (other.state) {
        if (other.state->isAlive()) state = new AliveState();
        else state = new DeadState();
    } else state = nullptr;
}

Cell& Cell::operator=(const Cell& other) {
    if (this == &other) return *this;
    delete state;
    if (other.state) {
        if (other.state->isAlive()) state = new AliveState();
        else state = new DeadState();
    } else state = nullptr;
    return *this;
}

Cell::Cell(Cell&& other) noexcept : state(other.state) {
    other.state = nullptr;
}

Cell& Cell::operator=(Cell&& other) noexcept {
    if (this != &other) {
        delete state;
        state = other.state;
        other.state = nullptr;
    }
    return *this;
}

bool Cell::isAlive() const { return state ? state->isAlive() : false; }

void Cell::setState(CellState* newState) {
    delete state;
    state = newState;
}

CellState* Cell::getState() const { return state; }
