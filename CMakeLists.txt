cmake_minimum_required(VERSION 3.20)
project(brine-and-beyond)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(brine-and-beyond
    src/main.cpp
    src/app/GameApp.cpp
    src/app/Player.cpp
    src/app/Camera.cpp
    src/world/Island.cpp
)
target_link_libraries(brine-and-beyond PRIVATE 
    SDL3::SDL3
    nlohmann_json::nlohmann_json)