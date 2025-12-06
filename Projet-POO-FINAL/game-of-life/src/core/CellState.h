#ifndef CELLSTATE_H
#define CELLSTATE_H

namespace core {

class CellState {
public:
    virtual ~CellState() {}
    virtual bool isAlive() const = 0;
    // Deprecated in favor of a Rule strategy; default returns nullptr so implementations are optional.
    virtual CellState* nextState(int /*neighbors*/) const { return nullptr; }
};

class DeadState : public CellState {
public:
    bool isAlive() const override {
        return false;
    }
    // Keep implementation but return nullptr by default (not used if Rule is used)
    CellState* nextState(int /*neighbors*/) const override { return nullptr; }
};

class AliveState : public CellState {
public:
    bool isAlive() const override {
        return true;
    }
    // Keep implementation but return nullptr by default (not used if Rule is used)
    CellState* nextState(int /*neighbors*/) const override { return nullptr; }
};

} // namespace core

#endif // CELLSTATE_H