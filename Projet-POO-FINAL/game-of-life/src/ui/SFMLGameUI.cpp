#include "SFMLGameUI.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <variant>
#include <fstream>
#include <iomanip>

namespace ui {

SFMLGameUI::SFMLGameUI(int cellSize, const std::string& title)
    : cellSize(cellSize), title(title) {
    window.create(sf::VideoMode(sf::Vector2u{800u, 600u}), title);
    window.setFramerateLimit(60);
}

SFMLGameUI::~SFMLGameUI() {
    if (window.isOpen()) window.close();
}

void SFMLGameUI::run(logic::GameController &controller) {
    bool paused = false;
    const auto tick = std::chrono::milliseconds(200);
    auto last = std::chrono::steady_clock::now();

    // Open logfile for diagnostics (absolute path to avoid working-directory issues)
    const char *logPath = "C:\\Users\\DELL XPS\\Documents\\Projet-POO-FINAL\\game-of-life\\game-log.txt";
    std::ofstream logFile(logPath, std::ios::app);
    if (logFile) {
        auto t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        logFile << "\n===== Game log start: " << std::put_time(std::localtime(&t), "%F %T") << " =====\n";
    }

    // Main loop: use SFML 3 variant-based Event API
    while (window.isOpen()) {
        // Drain and handle pending events (SFML 3: pollEvent() returns optional<Event>)
        while (auto event = window.pollEvent()) {
            // Log receipt of an event
            if (logFile) logFile << "Event polled\n";

            // Check for Close event
            if (event->is<sf::Event::Closed>()) {
                if (logFile) logFile << "Event: Closed\n";
                window.close();
                break;
            }
            // Check for KeyPressed event
            if (const auto* kp = event->getIf<sf::Event::KeyPressed>()) {
                if (logFile) logFile << "Event: KeyPressed code=" << static_cast<int>(kp->code) << "\n";
                if (kp->code == sf::Keyboard::Key::Escape) {
                    window.close();
                    break;
                } else if (kp->code == sf::Keyboard::Key::Space) {
                    paused = !paused;
                } else if (kp->code == sf::Keyboard::Key::N) {
                    controller.step();
                } else if (kp->code == sf::Keyboard::Key::R) {
                    controller.reset();
                }
            }
        }

        // Update automatically when not paused
        auto now = std::chrono::steady_clock::now();
        if (!paused && now - last >= tick) {
            controller.step();
            last = now;
        }

        // Render (guard drawGrid against invalid/empty grids)
        window.clear(sf::Color::Black);
        try {
            const auto &grid = controller.getGame().getGrid();
            if (grid.numRows() <= 0 || grid.numCols() <= 0) {
                // Nothing to draw yet; log and skip drawing to avoid divide-by-zero
                static bool warned = false;
                if (!warned) {
                    std::cerr << "SFMLGameUI: grid has zero rows/cols; skipping draw" << std::endl;
                    if (logFile) logFile << "grid has zero rows/cols; skipping draw\n";
                    warned = true;
                }
            } else {
                static bool printedInfo = false;
                if (!printedInfo) {
                    auto sz = window.getSize();
                    std::cerr << "SFMLGameUI: window size=" << sz.x << "x" << sz.y
                              << " grid=" << grid.numRows() << "x" << grid.numCols() << std::endl;
                    if (logFile) logFile << "window size=" << sz.x << "x" << sz.y
                                          << " grid=" << grid.numRows() << "x" << grid.numCols() << "\n";
                    printedInfo = true;
                }
                drawGrid(grid);
            }
        } catch (const std::exception &ex) {
            std::cerr << "SFMLGameUI: exception during drawGrid: " << ex.what() << std::endl;
            if (logFile) logFile << "exception during drawGrid: " << ex.what() << "\n";
        } catch (...) {
            std::cerr << "SFMLGameUI: unknown exception during drawGrid" << std::endl;
            if (logFile) logFile << "unknown exception during drawGrid\n";
        }
        window.display();
    }

    if (logFile) {
        auto t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        logFile << "===== Game log end: " << std::put_time(std::localtime(&t), "%F %T") << " =====\n";
        logFile.close();
    }
}

// Minimal IGameUI implementations (not used when run() drives the UI)
void SFMLGameUI::initialize() {}
std::string SFMLGameUI::getUserInput(const std::string& prompt) { return {}; }
void SFMLGameUI::displayGameState() {}
int SFMLGameUI::selectMode() { return 2; }
void SFMLGameUI::cleanup() {}
void SFMLGameUI::displayGrid(const core::Grid& grid) { drawGrid(grid); }
void SFMLGameUI::displayMessage(const std::string& message) { std::cerr << message << std::endl; }
void SFMLGameUI::waitForInput() {}

void SFMLGameUI::drawGrid(const core::Grid& grid) {
    const int rows = grid.numRows();
    const int cols = grid.numCols();
    float w = static_cast<float>(window.getSize().x);
    float h = static_cast<float>(window.getSize().y);
    float cellW = w / cols;
    float cellH = h / rows;

    // Keep cells square: choose the smaller dimension and center the grid
    float size = std::min(cellW, cellH);
    float gridW = size * cols;
    float gridH = size * rows;
    float offsetX = (w - gridW) / 2.f;
    float offsetY = (h - gridH) / 2.f;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            sf::RectangleShape rect(sf::Vector2f(size - 1.f, size - 1.f));
            rect.setPosition(sf::Vector2f(offsetX + j * size, offsetY + i * size));
            if (grid.isAlive(i, j)) rect.setFillColor(sf::Color::White);
            else rect.setFillColor(sf::Color(30,30,30));
            window.draw(rect);
        }
    }
}

} // namespace ui
