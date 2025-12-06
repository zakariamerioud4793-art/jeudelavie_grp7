#include <iostream>
#include "../core/Grid.h"
#include "../core/Rule.h"

int main() {
    using namespace core;

    // Create a 3x3 grid and set a horizontal blinker at row 1
    Grid g(3,3);
    g.setAlive(1,0,true);
    g.setAlive(1,1,true);
    g.setAlive(1,2,true);

    ConwayRule rule;

    // Step once: horizontal blinker should become vertical
    bool changed = g.step(rule);
    if (!changed) {
        std::cerr << "Test failed: grid.step returned no change\n";
        return 1;
    }

    Grid expected(3,3);
    expected.setAlive(0,1,true);
    expected.setAlive(1,1,true);
    expected.setAlive(2,1,true);

    if (!g.equals(expected)) {
        std::cerr << "Test failed: blinker did not evolve as expected" << std::endl;
        // Optional: print grid
        for (int i = 0; i < g.numRows(); ++i) {
            for (int j = 0; j < g.numCols(); ++j) {
                std::cerr << (g.isAlive(i,j) ? 'X' : '.');
            }
            std::cerr << '\n';
        }
        return 2;
    }

    std::cout << "PASS: blinker evolved correctly" << std::endl;
    return 0;
}
