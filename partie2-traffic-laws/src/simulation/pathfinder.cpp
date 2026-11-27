

#include <shared/types.hpp>

#include <simulation/pathfinder.hpp>

position Pathfinder::next_step(const Grid &grid, position start, position goal, Law &law) {
    if (start == goal) { return start; }

    return start; 
}
