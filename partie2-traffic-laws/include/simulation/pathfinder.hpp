#pragma once

#include <vector>

#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

class Pathfinder {
    public:
        static position next_step(
            const Grid& grid,
            position start,
            position goal,
            const Law& law,
            const std::vector<bool>* occupied = nullptr
        );
};
