#include "AStar.h"
#include <cstdlib>
#include <queue>
#include <vector>
#include <optional>
#include <functional>
#include <climits>
#include <array>
#include <algorithm>

struct FrontierNode{
    GridPosition position;
    int priority;

    bool operator>(const FrontierNode& other) const {
        return priority > other.priority;
    }
};


static int ManhattanDistance(GridPosition current, GridPosition goal){
    int x_distance = std::abs(current.x - goal.x);
    int y_distance = std::abs(current.y - goal.y);

    return x_distance + y_distance;
}

PathfindingResult RunAStar(const Farm& farm,GridPosition start, GridPosition goal){
    PathfindingResult result;

    if (!farm.IsWalkable(start.x, start.y)) {return result;}
    if (!farm.IsWalkable(goal.x, goal.y)) {return result;}

    std::priority_queue<FrontierNode, std::vector<FrontierNode>, std::greater<FrontierNode>> frontier;
    std::vector<std::optional<GridPosition>> parents;
    parents.resize(farm.GetWidth() * farm.GetHeight());

    std::vector<int> cost_so_far(farm.GetWidth() * farm.GetHeight(),INT_MAX);

    int start_index = start.y * farm.GetWidth() + start.x;
    cost_so_far[start_index] = 0;

    frontier.emplace(FrontierNode{start,0});
    result.visited.push_back(start);

    while (!frontier.empty()) {
        FrontierNode current_node = frontier.top();
        frontier.pop();

        GridPosition current = current_node.position;

        if (current == goal) {
            result.found = true;
            break;
        }

        GridPosition right_direction = {current.x + 1, current.y};
        GridPosition left_direction  = {current.x - 1, current.y};
        GridPosition up_direction    = {current.x, current.y - 1};
        GridPosition down_direction  = {current.x, current.y + 1};

        std::array<GridPosition, 4> neighbors = {right_direction,left_direction,up_direction,down_direction};

        int current_index = current.y * farm.GetWidth() + current.x;

        for (const GridPosition& neighbor : neighbors) {
            if (!farm.IsWalkable(neighbor.x, neighbor.y)) {continue;}

            int neighbor_index = neighbor.y * farm.GetWidth() + neighbor.x;
            int movement_cost = farm.GetMovementCost(neighbor.x, neighbor.y);
            int new_cost = cost_so_far[current_index] + movement_cost;


            if (new_cost < cost_so_far[neighbor_index]) {
                cost_so_far[neighbor_index] = new_cost;
                parents[neighbor_index] = current;

                int priority = new_cost + ManhattanDistance(neighbor, goal);

                frontier.push(FrontierNode{neighbor, priority});
                result.visited.push_back(neighbor);
            }
        }
    }

    if (result.found){
        GridPosition current = goal;
        while (!(current == start)) {
            result.path.push_back(current);

            int index = current.y * farm.GetWidth() + current.x;
            current = parents[index].value();
        }
        result.path.push_back(start);
    }
    std::reverse(result.path.begin(),result.path.end());

    return result;
}