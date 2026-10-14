cmake_minimum_required(VERSION 3.20)
project(thornfield LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_library(thornfield_core
    src/world/Farm.cpp
    src/simulation/Peasant.cpp
    src/simulation/GameTime.cpp
    src/simulation/Season.cpp
    src/simulation/Crop.cpp
    src/world/Tile.cpp
    src/world/MapLoader.cpp
    src/pathfinding/BreadthFirstSearch.cpp
    src/pathfinding/AStar.cpp
)

target_include_directories(thornfield_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_executable(thornfield
    src/main.cpp
    src/app/GameApp.cpp
    src/app/Camera.cpp
)

target_include_directories(thornfield PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(thornfield PRIVATE
    thornfield_core
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
    SDL3_image::SDL3_image
)
