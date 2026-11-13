#pragma once

#include <string>
#include <vector>
#include <optional>
#include <map>

struct TelemetryGoal{
    int x;
    int y;
};

struct TelemetryPathfinding{
    std::string algorithm;
    bool found;
    bool active;
    int planned_steps;
    int remaining_steps;
    int discovered_count;
};

struct TelemetryAgent{
    int id;
    int grid_x;
    int grid_y;
    std::string direction;
    std::map<std::string, int> inventory;
    std::string controller;
    std::optional<TelemetryGoal> goal;
    TelemetryPathfinding pathfinding; 
};

struct TelemetryEvent{
    int sequence;
    std::string message;
};

struct TelemetryWorld {
    int width;
    int height;
    int day;
    std::string season;
};

struct TelemetrySnapshot {
    std::string protocol;
    int version;
    std::string type;
    std::string session_id;
    TelemetryWorld world;
    std::vector<TelemetryAgent> agents;
    std::vector<TelemetryEvent> events;
};