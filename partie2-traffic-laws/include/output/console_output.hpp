#pragma once

#include <iomanip>
#include <iostream>
#include <string>

#include <shared/config.hpp>
#include <simulation/law.hpp>
#include <simulation/simulation.hpp>

class ConsoleOutput {
    public:
        static void print_banner(const std::string& title, bool quiet = false) {
            if (quiet) { return; }
            std::string line(52, '=');
            std::cout << "\n" << line << "\n"
                      << "  " << title << "\n"
                      << line << "\n";
        }

        static void print_simulation_summary(const Simulation& sim, const Config& cfg, const Law& law) {
            if (cfg.quiet) { return; }
            const Metrics& m = sim.metrics();
            std::cout << std::fixed << std::setprecision(2)
                      << "=== Simulation Results ===\n"
                      << "Law                  : " << law.name() << "\n"
                      << "Grid size            : " << cfg.size << "x" << cfg.size << "\n"
                      << "Robots               : " << sim.robot_count() << "\n"
                      << "Steps                : " << cfg.steps << "\n"
                      << "Seed                 : " << cfg.seed << "\n"
                      << "Conflict policy      : " << cfg.conflict << "\n"
                      << "Obstacles ratio      : " << cfg.obstacles << "\n"
                      << "Cheaters ratio       : " << cfg.cheaters << "\n"
                      << "--------------------------\n"
                      << "Total conflicts      : " << m.total_conflicts << "\n"
                      << "Destinations reached : " << m.destinations_reached << "\n"
                      << "Avg steps per trip   : " << m.average_steps_per_trip() << "\n"
                      << "Idle steps           : " << m.idle_steps << "\n";
        }

        static void print_export_confirmation(const std::string& filepath, bool quiet = false) {
            if (quiet || filepath.empty()) { return; }
            std::cout << "Exported results to '" << filepath << "'\n";
        }
};

