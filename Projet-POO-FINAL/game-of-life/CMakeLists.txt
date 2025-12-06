cmake_minimum_required(VERSION 3.10)

# Set the project name
project(GameOfLife)

# Set the C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directories
include_directories(src)

# Source files
file(GLOB_RECURSE SOURCES
    src/*.cpp
)

# Create the executable
add_executable(GameOfLife ${SOURCES})

# Link any necessary libraries (e.g., SFML)
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
target_link_libraries(GameOfLife sfml-graphics sfml-window sfml-system)