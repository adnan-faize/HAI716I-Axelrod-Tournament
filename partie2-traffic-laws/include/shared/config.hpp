#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <string>

struct Config {
    uint32_t size = 10;
    int robots = -1;
    double density = -1.0;
    int destinations = 10;
    int max_steps = 5000;
    uint32_t seed = 42;
    std::string conflict = "priority";
    double obstacles = 0.0;
    double cheaters = 0.0;
    std::string output = "";
    bool quiet = false;

    void validate(bool needs_robots = true) const {
        if (size < 4) { throw std::invalid_argument("--size must be >= 4"); }
        if (destinations < 1) { throw std::invalid_argument("--destinations must be >= 1"); }
        if (max_steps < 1) { throw std::invalid_argument("--max-steps must be >= 1"); }
        if (obstacles < 0.0 || obstacles > 0.8) { throw std::invalid_argument("--obstacles must be in [0.0, 0.8]"); }
        if (cheaters < 0.0 || cheaters > 1.0) { throw std::invalid_argument("--cheaters must be in [0.0, 1.0]"); }
        if (conflict != "cancel" && conflict != "priority" && conflict != "random") {
            throw std::invalid_argument("--conflict must be cancel, priority, or random");
        }
        if (!needs_robots) { return; }
        if (robots != -1 && density >= 0.0) { throw std::invalid_argument("--robots and --density are mutually exclusive"); }
        if (robots != -1 && robots < 1) { throw std::invalid_argument("--robots must be >= 1"); }
        if (density >= 0.0 && (density <= 0.0 || density >= 1.0)) {
            throw std::invalid_argument("--density must be in (0.0, 1.0)");
        }
    }

    int resolved_robots(int free_cells) const {
        if (robots != -1) { return robots; }
        if (density >= 0.0) {
            return std::clamp(static_cast<int>(std::round(density * free_cells)), 1, free_cells);
        }
        return 20;
    }
};
