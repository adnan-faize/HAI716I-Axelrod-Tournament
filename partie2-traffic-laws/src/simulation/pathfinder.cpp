

#include <shared/types.hpp>

#include <simulation/pathfinder.hpp>

position Pathfinder::next_step(const Grid &grid, position start, position goal, const Law &law) {
    if (start == goal) { return start; }
    const int total_cells = grid.size() * grid.size();
    const int start_indedx = grid.to_index(start);
    const int goal_index = grid.to_index(goal);
    // TODO
    return start;
}
