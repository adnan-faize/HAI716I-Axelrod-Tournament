#pragma once

#include <cstdint>
#include <stdexcept>

struct Config {
    uint32_t size = 10;
    int robots = -1;
    double density = -1.0;
    int steps = 1000;
    uint speed = 42;
    std::string conflict = "priority";
    double obstacles = 0.0;
    double cheaters = 0.0;
    std::string output = "";
    bool quiet = false;

    void validate(bool needs_robots = true) const {
        if (size < 4) { throw std::invalid_argument("--size must be >= 4"); }
        if (obstacles < 0.0 || obstacles > 0.8) { throw std::invalid_argument("--obstacles must be in [0.0, 0.8]"); }
        if (cheaters < 0.0 || cheaters > 1.0) { throw std::invalid_argument("--cheaters must be in [0.0, 1.0]"); }
        if (conflict != "cancel" && conflict != "priority" && conflict != "random") { throw std::invalid_argument("--conflict must be cancel, priority, or random"); }
        if (!needs_robots) { return; }
        if (robots != -1 && density >= 0.0) { throw std::invalid_argument("--robots and --density are mutually exclusive"); }
        // TODO ...
    }
};
