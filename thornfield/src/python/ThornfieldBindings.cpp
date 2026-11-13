#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "simulation/Crop.h"
#include "simulation/Season.h"
#include "simulation/Peasant.h"

#include "world/Tile.h"
#include "world/WorldObject.h"

#include "simulation/agent/AgentAction.h"
#include "simulation/agent/AgentObservation.h"
#include "simulation/environment/StepResult.h"
#include "simulation/environment/Environment.h"
#include "simulation/environment/EnvironmentFactory.h"

namespace py = pybind11;

PYBIND11_MODULE(thornfield_cpp, m)
{
    m.doc() = "Thornfield C++ simulation bindings";

    m.def("create_environment_from_map",CreateEnvironmentFromMap);

    py::enum_<AgentActionType>(m, "AgentActionType")
        .value("Wait", AgentActionType::Wait)
        .value("Move", AgentActionType::Move)
        .value("Till", AgentActionType::Till)
        .value("Plant", AgentActionType::Plant)
        .value("Harvest", AgentActionType::Harvest);

    py::enum_<CropType>(m, "CropType")
        .value("Wheat", CropType::Wheat)
        .value("Corn", CropType::Corn)
        .value("Carrot", CropType::Carrot)
        .value("Potato", CropType::Potato);

    py::enum_<TileType>(m, "TileType")
        .value("Grass", TileType::Grass)
        .value("Soil", TileType::Soil)
        .value("Water", TileType::Water)
        .value("Stone", TileType::Stone)
        .value("Path", TileType::Path);

    py::enum_<GrowthStage>(m, "GrowthStage")
        .value("Seed", GrowthStage::Seed)
        .value("Sprout", GrowthStage::Sprout)
        .value("Growing", GrowthStage::Growing)
        .value("Mature", GrowthStage::Mature);

    py::enum_<WorldObjectType>(m, "WorldObjectType")
        .value("Tree", WorldObjectType::Tree)
        .value("Fence", WorldObjectType::Fence)
        .value("House", WorldObjectType::House)
        .value("Bridge", WorldObjectType::Bridge)
        .value("Flower", WorldObjectType::Flower)
        .value("Sign", WorldObjectType::Sign)
        .value("Rock", WorldObjectType::Rock);

    py::enum_<Direction>(m, "Direction")
        .value("Up", Direction::Up)
        .value("Down", Direction::Down)
        .value("Left", Direction::Left)
        .value("Right", Direction::Right);
    
    py::enum_<Season>(m, "Season")
        .value("Spring", Season::Spring)
        .value("Summer", Season::Summer)
        .value("Autumn", Season::Autumn)
        .value("Winter", Season::Winter);

    py::class_<ObservedTile>(m, "ObservedTile")
        .def(py::init<>())
        .def_readwrite("x", &ObservedTile::x)
        .def_readwrite("y", &ObservedTile::y)
        .def_readwrite("tile_type", &ObservedTile::tile_type)
        .def_readwrite("walkable", &ObservedTile::walkable)
        .def_readwrite("crop_type", &ObservedTile::crop_type)
        .def_readwrite("growth_stage", &ObservedTile::growth_stage)
        .def_readwrite("world_object_type", &ObservedTile::world_object_type);


    py::class_<AgentAction>(m, "AgentAction")
        .def(py::init<>())
        .def_readwrite("type", &AgentAction::type)
        .def_readwrite("dx", &AgentAction::dx)
        .def_readwrite("dy", &AgentAction::dy)
        .def_readwrite("crop_type", &AgentAction::crop_type);

    py::class_<ObservedAgent>(m, "ObservedAgent")
        .def(py::init<>())
        .def_readwrite("grid_x", &ObservedAgent::grid_x)
        .def_readwrite("grid_y", &ObservedAgent::grid_y)
        .def_readwrite("direction", &ObservedAgent::direction)
        .def_readwrite("inventory", &ObservedAgent::inventory);

    py::class_<AgentObservation>(m, "AgentObservation")
        .def(py::init<>())
        .def_readwrite("world_width", &AgentObservation::world_width)
        .def_readwrite("world_height", &AgentObservation::world_height)
        .def_readwrite("day", &AgentObservation::day)
        .def_readwrite("current_season", &AgentObservation::current_season)
        .def_readwrite("agent", &AgentObservation::agent)
        .def_readwrite("tiles", &AgentObservation::tiles);

    py::class_<StepResult>(m, "StepResult")
        .def(py::init<>())
        .def_readwrite("action_succeeded", &StepResult::action_succeeded)
        .def_readwrite("observation", &StepResult::observation);

    py::class_<Environment>(m, "Environment")
        .def("reset", &Environment::reset)
        .def("observe", &Environment::observe)
        .def("step", &Environment::step);
}