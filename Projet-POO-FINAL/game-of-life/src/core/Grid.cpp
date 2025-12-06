#include "Grid.h"
#include "Cell.h"
#include "Rule.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <optional>

namespace core {

Grid::Grid(int r, int c) : rows(r), cols(c) {
    grid.reserve(rows);
    for (int i = 0; i < rows; ++i) {
        std::vector<Cell> row;
        row.reserve(cols);
        for (int j = 0; j < cols; ++j) {
            row.emplace_back(new DeadState());
        }
        grid.push_back(std::move(row));
    }
}

int Grid::numRows() const { return rows; }
int Grid::numCols() const { return cols; }

bool Grid::isAlive(int i, int j) const {
    return grid[i][j].isAlive();
}

void Grid::setAlive(int i, int j, bool alive) {
    if (alive) grid[i][j].setState(new AliveState());
    else grid[i][j].setState(new DeadState());
}

int Grid::countAliveNeighbors(int i, int j) const {
    int count = 0;
    for (int di = -1; di <= 1; ++di) {
        for (int dj = -1; dj <= 1; ++dj) {
            if (di == 0 && dj == 0) continue;
            int ni = i + di;
            int nj = j + dj;
            if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
                if (grid[ni][nj].isAlive()) count++;
            }
        }
    }
    return count;
}

bool Grid::step(const Rule &rule) {
    std::vector<std::vector<bool>> nextAlive(rows, std::vector<bool>(cols, false));
    bool changed = false;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            bool cur = grid[i][j].isAlive();
            int n = countAliveNeighbors(i, j);
            bool nxt = rule.next(cur, n);
            nextAlive[i][j] = nxt;
            if (nxt != cur) changed = true;
        }
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            setAlive(i, j, nextAlive[i][j]);
        }
    }
    return changed;
}

bool Grid::equals(const Grid &other) const {
    if (rows != other.rows || cols != other.cols) return false;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (isAlive(i, j) != other.isAlive(i, j)) return false;
        }
    }
    return true;
}

void Grid::randomize(int aliveEvery) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            bool alive = (rand() % aliveEvery) == 0;
            setAlive(i, j, alive);
        }
    }
}

std::optional<Grid> Grid::fromFile(const std::string &path) {
    std::ifstream in(path);
    if (!in) return std::nullopt;
    int r = 0, c = 0;
    if (!(in >> r >> c)) return std::nullopt;
    Grid g(r, c);
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            int v = 0;
            if (!(in >> v)) return std::nullopt;
            g.setAlive(i, j, v != 0);
        }
    }
    return g;
}

bool Grid::writeToFile(const std::string &path) const {
    std::ofstream out(path);
    if (!out) return false;
    out << rows << " " << cols << "\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            out << (isAlive(i, j) ? 1 : 0);
            if (j + 1 < cols) out << ' ';
        }
        out << "\n";
    }
    return true;
}

} // namespace core