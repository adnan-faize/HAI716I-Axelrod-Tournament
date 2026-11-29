#pragma once

#include <cstdlib>

struct position {
    int x = 0;
    int y = 0;

    bool operator == (const position& other) const { return x == other.x && y == other.y; }
    bool operator != (const position& other) const { return !(*this == other); }
};

struct Robot {
    int id = 0;
    position pos {};
    position destination {};
    int steps_in_current_trip = 0;
    int destinations_remaining = 0;
    int stuck_steps = 0;
    bool is_cheater = false;
};

struct Metrics {
    int steps_taken = 0;
    size_t total_conflicts = 0;
    size_t destinations_reached = 0;
    size_t total_trip_steps = 0;
    size_t idle_steps = 0;

    double average_steps_per_trip() const;
};

inline double Metrics::average_steps_per_trip() const {
    if (destinations_reached == 0) [[unlikely]] { return 0.0; }
    return static_cast<double>(total_trip_steps) / static_cast<double>(destinations_reached);
}
