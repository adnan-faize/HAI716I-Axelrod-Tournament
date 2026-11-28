#pragma once

#include <vector>

#include <shared/fast_rng.hpp>
#include <shared/types.hpp>

class Law;

class Grid {
    private:
        int m_n;
        std::vector<bool> m_obstacles;

    public:
        explicit Grid(int n);

        int size() const;
        bool in_bounds(position pos) const;
        int to_index(position pos) const;
        position from_index(int index) const;

        bool is_obstacle(position pos) const;
        void set_obstacle(position pos, bool blocked);
        int free_cell_count() const;

        position random_free_cell(FastRng& rng) const;
};
