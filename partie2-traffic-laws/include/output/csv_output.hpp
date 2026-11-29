#pragma once

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <shared/config.hpp>
#include <shared/types.hpp>
#include <simulation/law.hpp>
#include <simulation/simulation.hpp>

struct SimulationRecord {
    std::string law;
    uint32_t size = 0;
    int robots = 0;
    int destinations = 0;
    int max_steps = 0;
    uint32_t seed = 0;
    std::string conflict;
    double obstacles = 0.0;
    double cheaters = 0.0;
    Metrics metrics {};

    static SimulationRecord from_simulation(const Simulation& sim, const Config& cfg, const Law& law) {
        return {
            .law = law.name(),
            .size = cfg.size,
            .robots = sim.robot_count(),
            .destinations = cfg.destinations,
            .max_steps = cfg.max_steps,
            .seed = cfg.seed,
            .conflict = cfg.conflict,
            .obstacles = cfg.obstacles,
            .cheaters = cfg.cheaters,
            .metrics = sim.metrics()
        };
    }
};

class CsvOutput {
    private:
        static void ensure_parent_dir(const std::string& filepath) {
            std::filesystem::path p(filepath);
            if (p.has_parent_path()) {
                std::filesystem::create_directories(p.parent_path());
            }
        }

        static void write_header(std::ofstream& out) {
            out << "law,size,robots,destinations,max_steps,steps_taken,seed,conflict,obstacles,cheaters,"
                   "total_conflicts,destinations_reached,avg_steps_per_trip,idle_steps\n";
        }

        static void write_row(std::ofstream& out, const SimulationRecord& r) {
            out << r.law << ","
                << r.size << ","
                << r.robots << ","
                << r.destinations << ","
                << r.max_steps << ","
                << r.metrics.steps_taken << ","
                << r.seed << ","
                << r.conflict << ","
                << r.obstacles << ","
                << r.cheaters << ","
                << r.metrics.total_conflicts << ","
                << r.metrics.destinations_reached << ","
                << r.metrics.average_steps_per_trip() << ","
                << r.metrics.idle_steps << "\n";
        }

    public:
        static bool export_run(const SimulationRecord& record, const std::string& filepath, bool append = true) {
            if (filepath.empty()) { return true; }
            ensure_parent_dir(filepath);

            const bool write_hdr = !append ||
                                   !std::filesystem::exists(filepath) ||
                                   std::filesystem::file_size(filepath) == 0;

            std::ios::openmode mode = append ? std::ios::app : std::ios::trunc;
            std::ofstream out(filepath, mode);
            if (!out) {
                std::cerr << "Failed to open CSV output file: " << filepath << std::endl;
                return false;
            }

            if (write_hdr) { write_header(out); }
            write_row(out, record);
            return true;
        }

        static bool export_batch(const std::vector<SimulationRecord>& records, const std::string& filepath) {
            if (filepath.empty()) { return true; }
            ensure_parent_dir(filepath);

            std::ofstream out(filepath, std::ios::trunc);
            if (!out) {
                std::cerr << "Failed to open CSV output file: " << filepath << std::endl;
                return false;
            }

            write_header(out);
            for (const auto& r : records) {
                write_row(out, r);
            }
            return true;
        }
};

