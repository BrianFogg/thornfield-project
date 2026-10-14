#include "BreadthFirstSearch.h"
#include <optional>
#include <queue>
#include <array>
#include <algorithm>

PathfindingResult RunBreadthFirstSearch(const Farm& farm,GridPosition start, GridPosition goal){
    PathfindingResult result;

    if (!farm.IsWalkable(start.x, start.y)) {return result;}
    if (!farm.IsWalkable(goal.x, goal.y)) {return result;}

    std::queue<GridPosition> frontier;
    std::vector<std::optional<GridPosition>> parents;
    parents.resize(farm.GetWidth() * farm.GetHeight());

    frontier.push(start);
    result.visited.push_back(start);

    while(!frontier.empty()){
        GridPosition current = frontier.front();
        frontier.pop();

        if (current==goal){
            result.found = true;
            break;
        }

        GridPosition right_direction = {current.x + 1,current.y};
        GridPosition left_direction = {current.x - 1,current.y};
        GridPosition up_direction = {current.x,current.y-1};
        GridPosition down_direction = {current.x,current.y+1};

        std::array<GridPosition, 4> neighbors = {right_direction,left_direction,up_direction,down_direction};
        bool already_visited = false;
        for (const GridPosition& neighbor : neighbors) {
            already_visited = false;
            if (farm.IsWalkable(neighbor.x, neighbor.y)){
                for (size_t i=0;i<result.visited.size();i++){
                    if (neighbor == result.visited[i]){already_visited=true;break;}
                }
                if (already_visited){continue;}
                int index = neighbor.y * farm.GetWidth() + neighbor.x;
                parents[index] = current;
                frontier.push(neighbor);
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