cmake_minimum_required(VERSION 3.20)
project(thornfield)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_executable(thornfield
    src/main.cpp
    src/app/GameApp.cpp
    src/app/Player.cpp
    src/app/Camera.cpp
    src/world/Island.cpp
)
target_link_libraries(thornfield PRIVATE 
    SDL3::SDL3
    nlohmann_json::nlohmann_json)