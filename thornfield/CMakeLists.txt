cmake_minimum_required(VERSION 3.20)
project(thornfield LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

add_library(thornfield_core
    src/world/Farm.cpp
    src/simulation/Peasant.cpp
    src/simulation/GameTime.cpp
    src/simulation/Season.cpp
    src/simulation/Crop.cpp
    src/simulation/CropDefinition.cpp
    src/world/Tile.cpp
    src/world/MapLoader.cpp
    src/world/WorldObject.cpp
    src/pathfinding/BreadthFirstSearch.cpp
    src/pathfinding/AStar.cpp
    src/simulation/agent/ApplyAgentAction.cpp
    src/simulation/agent/BuildAgentObservation.cpp
    src/simulation/environment/Environment.cpp
    src/simulation/environment/EnvironmentFactory.cpp
)

target_include_directories(thornfield_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

#thornfield telemetry
add_library(thornfield_telemetry
    src/telemetry/TelemetrySerializer.cpp
    src/telemetry/TelemetryPublisher.cpp
    src/telemetry/TelemetrySocket.cpp
    src/telemetry/TelemetryMap.cpp
)

if(WIN32)
    target_link_libraries(thornfield_telemetry PRIVATE
        ws2_32
    )
endif()

target_include_directories(thornfield_telemetry PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(thornfield_telemetry PRIVATE
    thornfield_core
    nlohmann_json::nlohmann_json
)

#Agent Controller
add_library(thornfield_control
    src/control/ControlSerializer.cpp
    src/control/ControlServer.cpp
    src/control/ControlSocket.cpp
)

if(WIN32)
    target_link_libraries(thornfield_control PRIVATE
        ws2_32
    )
endif()

target_include_directories(thornfield_control PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(thornfield_control PRIVATE
    nlohmann_json::nlohmann_json
)

add_executable(thornfield
    src/main.cpp
    src/app/GameApp.cpp
    src/app/Camera.cpp
    src/app/rendering/GameAppRenderWorld.cpp
    src/app/rendering/GameAppRenderPathfinding.cpp
    src/app/rendering/GameAppRenderPeasant.cpp
    src/app/rendering/GameAppRenderUI.cpp
)

target_include_directories(thornfield PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(thornfield PRIVATE
    thornfield_core
    thornfield_telemetry
    thornfield_control
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
    SDL3_image::SDL3_image
)

# Python Binding
pybind11_add_module(
    thornfield_cpp
    src/python/ThornfieldBindings.cpp
)

target_link_libraries(
    thornfield_cpp
    PRIVATE thornfield_core
)

set_target_properties(thornfield_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)