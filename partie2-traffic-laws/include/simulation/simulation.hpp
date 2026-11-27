#pragma once

#include <simulation/law.hpp>
#include <shared/config.hpp>

class Simulation {
    private:
        Config m_cfg;
        const Law& m_law;
        const Law& m_none_law;
        Grid m_grid;

        position assign_new_destination(position current);
        void resolve_conflicts(std::vector<position>& intended);
        
    public:
        Simulation(const Config& cfg, const Law& law);
        void step();

        const Grid& grid() const;
};
