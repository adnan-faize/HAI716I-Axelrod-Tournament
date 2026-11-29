#pragma once

#include <vector>

#include <shared/config.hpp>
#include <shared/fast_rng.hpp>
#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

class Simulation {
    private:
        Config m_cfg;
        const Law& m_law;
        const Law& m_none_law;
        Grid m_grid;
        FastRng m_rng;
        std::vector<Robot> m_robots;
        Metrics m_metrics;

        position assign_new_destination(position current);
        void resolve_conflicts(std::vector<position>& intended);

    public:
        Simulation(const Config& cfg, const Law& law);
        void step();
        bool is_finished() const;

        const Grid& grid() const;
        const std::vector<Robot>& robots() const;
        const Metrics& metrics() const;
        int robot_count() const;
};
