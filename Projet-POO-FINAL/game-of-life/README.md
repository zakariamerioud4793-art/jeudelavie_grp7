# Game of Life

 cd "c:\Users\DELL XPS\Documents\Projet-POO-FINAL\game-of-life"; g++ -std=c++17 -I src -I src/core -I src/ui -I src/logic -I src/utils -I "C:\SFML-3.0.2\include" src/main.cpp src/core/Cell.cpp src/core/Game.cpp src/core/Grid.cpp src/logic/GameController.cpp src/ui/ConsoleUI.cpp src/ui/SFMLGameUI.cpp src/utils/FileManager.cpp src/utils/Logger.cpp src/modes/ModeSelector.cpp -L "C:\SFML-3.0.2\lib" -lsfml-graphics -lsfml-window -lsfml-system -lopengl32 -lgdi32 -lwinmm -lws2_32 -o build/game.exe


cd "c:\Users\DELL XPS\Documents\Projet-POO-FINAL\game-of-life"; g++ -std=c++17 -I src -I src/core -I src/ui -I src/logic -I src/utils -I "C:\SFML-3.0.2\include" src/core/Grid.cpp src/core/Cell.cpp src/tests/test_grid.cpp -o build/test_grid.exe

## Overview
The Game of Life is a cellular automaton devised by mathematician John Conway. It consists of a grid of cells that can be either alive or dead. The state of each cell changes based on a set of rules that determine whether a cell lives, dies, or is born in the next generation.

## Project Structure
The project is organized into several directories and files, each serving a specific purpose:

- **src/**: Contains the source code for the application.
  - **main.cpp**: Entry point of the application that prompts the user to select between console mode or SFML mode.
  - **core/**: Contains the core classes for the game logic.
    - **CellState.h**: Defines the abstract base class for cell states.
    - **Cell.h**: Represents a cell in the grid and manages its state.
    - **Grid.h**: Encapsulates the matrix of cells and handles their evolution.
    - **Grid.cpp**: Implements the methods for the Grid class.
    - **Rule.h**: Defines the abstract base class for rules governing cell evolution.
    - **Game.h**: Orchestrates the grid and the rule for the game.
  - **logic/**: Contains classes that manage game logic and interactions.
    - **GameController.h**: Manages the game logic and user interactions.
    - **GameController.cpp**: Implements the GameController methods.
  - **ui/**: Contains user interface classes for console and graphical modes.
    - **IGameUI.h**: Interface for user interaction methods.
    - **ConsoleUI.h**: Implements console-based interaction.
    - **ConsoleUI.cpp**: Implements methods for console interaction.
    - **SFMLGameUI.h**: Implements graphical interaction using SFML.
    - **SFMLGameUI.cpp**: Implements methods for graphical interaction.
  - **utils/**: Contains utility classes for file management and logging.
    - **FileManager.h**: Provides methods for file operations.
    - **FileManager.cpp**: Implements file management methods.
    - **Logger.h**: Provides logging methods.
    - **Logger.cpp**: Implements logging methods.
  - **modes/**: Contains classes for selecting the game mode.
    - **ModeSelector.h**: Handles the selection of console or SFML mode.
    - **ModeSelector.cpp**: Implements the mode selection methods.

## Setup Instructions
1. Clone the repository:
   ```
   git clone <repository-url>
   ```
2. Navigate to the project directory:
   ```
   cd game-of-life
   ```
3. Build the project using CMake:
   ```
   mkdir build
   cd build
   cmake ..
   make
   ```

## Usage
To run the application, execute the following command:
```
./game-of-life
```
You will be prompted to choose between two modes:
1. Console Mode
2. SFML Mode

Select the desired mode to start the game.

## Contributing
Contributions are welcome! Please feel free to submit a pull request or open an issue for any suggestions or improvements.

## License
This project is licensed under the MIT License. See the LICENSE file for details.