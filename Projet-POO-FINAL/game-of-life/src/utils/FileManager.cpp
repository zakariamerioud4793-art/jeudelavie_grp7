#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <optional>

std::optional<core::Grid> FileManager::loadGridFromFile(const std::string& path) {
    std::ifstream inFile(path);
    if (!inFile) return std::nullopt;

    int rows = 0, cols = 0;
    if (!(inFile >> rows >> cols)) return std::nullopt;

    core::Grid grid(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int value = 0;
            if (!(inFile >> value)) return std::nullopt;
            grid.setAlive(i, j, value != 0);
        }
    }
    return grid;
}
bool FileManager::saveGridToFile(const std::string& path, const core::Grid& grid) {
    std::ofstream outFile(path);
    if (!outFile) return false;

    outFile << grid.numRows() << " " << grid.numCols() << "\n";
    for (int i = 0; i < grid.numRows(); ++i) {
        for (int j = 0; j < grid.numCols(); ++j) {
            outFile << (grid.isAlive(i, j) ? 1 : 0);
            if (j + 1 < grid.numCols()) outFile << ' ';
        }
        outFile << "\n";
    }
    return true;
}