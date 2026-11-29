#include <algorithm>
#include <cmath>
#include <map>
#include <numeric>
#include <stdexcept>
#include <vector>

#include <simulation/pathfinder.hpp>
#include <simulation/simulation.hpp>

namespace {
    const std::string kNoneLawName = "none";
}

Simulation::Simulation(const Config& cfg, const Law& law)
    : m_cfg(cfg)
    , m_law(law)
    , m_none_law(LawRegistry::get(kNoneLawName))
    , m_grid(static_cast<int>(cfg.size))
    , m_rng(cfg.seed)
{
    m_law.validate_grid(m_grid);

    const int n = m_grid.size();
    const int total_cells = n * n;

    if (m_cfg.obstacles > 0.0) {
        const int num_obstacles = static_cast<int>(std::round(m_cfg.obstacles * total_cells));
        std::vector<int> indices(total_cells);
        std::iota(indices.begin(), indices.end(), 0);
        m_rng.shuffle(indices);
        for (int i = 0; i < num_obstacles; ++i) {
            m_grid.set_obstacle(m_grid.from_index(indices[i]), true);
        }
    }

    const int free_cells = m_grid.free_cell_count();
    const int num_robots = m_cfg.resolved_robots(free_cells);
    if (num_robots > free_cells) {
        throw std::invalid_argument(
            "Requested " + std::to_string(num_robots) +
            " robots, but only " + std::to_string(free_cells) + " free cells exist"
        );
    }

    std::vector<position> free_positions;
    free_positions.reserve(free_cells);
    for (int i = 0; i < total_cells; ++i) {
        position p = m_grid.from_index(i);
        if (!m_grid.is_obstacle(p)) {
            free_positions.push_back(p);
        }
    }
    m_rng.shuffle(free_positions);

    const int num_cheaters = static_cast<int>(std::round(m_cfg.cheaters * num_robots));
    std::vector<int> robot_order(num_robots);
    std::iota(robot_order.begin(), robot_order.end(), 0);
    m_rng.shuffle(robot_order);
    std::vector<bool> cheater_flags(num_robots, false);
    for (int i = 0; i < num_cheaters; ++i) {
        cheater_flags[robot_order[i]] = true;
    }

    m_robots.reserve(num_robots);
    for (int i = 0; i < num_robots; ++i) {
        Robot r;
        r.id = i;
        r.pos = free_positions[i];
        r.destination = assign_new_destination(r.pos);
        r.steps_in_current_trip = 0;
        r.destinations_remaining = m_cfg.destinations;
        r.is_cheater = cheater_flags[i];
        m_robots.push_back(r);
    }
}

position Simulation::assign_new_destination(position current) {
    if (m_grid.free_cell_count() <= 1) { return current; }
    position dest = m_grid.random_free_cell(m_rng);
    while (dest == current) {
        dest = m_grid.random_free_cell(m_rng);
    }
    return dest;
}

void Simulation::resolve_conflicts(std::vector<position>& intended) {
    const int n_robots = static_cast<int>(m_robots.size());
    bool count_initial_conflicts = true;

    while (true) {
        bool changed = false;

        // 1. Detect and resolve swap (head-on) conflicts: i -> pos[j] and j -> pos[i]
        for (int i = 0; i < n_robots; ++i) {
            if (m_robots[i].destinations_remaining <= 0 || intended[i] == m_robots[i].pos) { continue; }
            for (int j = i + 1; j < n_robots; ++j) {
                if (m_robots[j].destinations_remaining <= 0 || intended[j] == m_robots[j].pos) { continue; }
                if (intended[i] == m_robots[j].pos && intended[j] == m_robots[i].pos) {
                    if (count_initial_conflicts) {
                        m_metrics.total_conflicts++;
                    }
                    intended[i] = m_robots[i].pos;
                    intended[j] = m_robots[j].pos;
                    changed = true;
                }
            }
        }

        // 2. Detect and resolve vertex conflicts: multiple active robots targeting the same cell
        std::map<int, std::vector<int>> targets;
        for (int i = 0; i < n_robots; ++i) {
            if (m_robots[i].destinations_remaining <= 0) { continue; }
            targets[m_grid.to_index(intended[i])].push_back(i);
        }

        for (auto& [cell_idx, group] : targets) {
            (void)cell_idx;
            if (group.size() <= 1) { continue; }

            if (count_initial_conflicts) {
                m_metrics.total_conflicts++;
            }

            if (m_cfg.conflict == "cancel") {
                for (int idx : group) {
                    if (intended[idx] != m_robots[idx].pos) {
                        intended[idx] = m_robots[idx].pos;
                        changed = true;
                    }
                }
            } else {
                // If a robot is already occupying this cell and staying put, it must keep it.
                int winner = -1;
                for (int idx : group) {
                    if (intended[idx] == m_robots[idx].pos) {
                        winner = idx;
                        break;
                    }
                }

                if (winner == -1) {
                    if (m_cfg.conflict == "priority") {
                        winner = *std::min_element(group.begin(), group.end(),
                            [&](int a, int b) { return m_robots[a].id < m_robots[b].id; });
                    } else { // "random"
                        uint32_t pick = m_rng.next_bounded_u32(static_cast<uint32_t>(group.size()));
                        winner = group[pick];
                    }
                }

                for (int idx : group) {
                    if (idx != winner && intended[idx] != m_robots[idx].pos) {
                        intended[idx] = m_robots[idx].pos;
                        changed = true;
                    }
                }
            }
        }

        count_initial_conflicts = false;
        if (!changed) { break; }
    }
}

void Simulation::step() {
    const size_t n_robots = m_robots.size();
    std::vector<position> intended(n_robots);

    m_metrics.steps_taken++;

    const int total_cells = m_grid.size() * m_grid.size();
    std::vector<bool> occupied(total_cells, false);
    for (const Robot& r : m_robots) {
        if (r.destinations_remaining > 0) {
            occupied[m_grid.to_index(r.pos)] = true;
        }
    }

    for (size_t i = 0; i < n_robots; ++i) {
        if (m_robots[i].destinations_remaining <= 0) {
            intended[i] = m_robots[i].pos;
            continue;
        }
        const Law& active_law = m_robots[i].is_cheater ? m_none_law : m_law;
        const std::vector<bool>* avoid = (m_robots[i].stuck_steps >= 2) ? &occupied : nullptr;
        intended[i] = Pathfinder::next_step(m_grid, m_robots[i].pos, m_robots[i].destination, active_law, avoid);
    }

    resolve_conflicts(intended);

    for (size_t i = 0; i < n_robots; ++i) {
        if (m_robots[i].destinations_remaining <= 0) {
            m_robots[i].pos = intended[i];
            continue;
        }

        if (intended[i] == m_robots[i].pos) {
            m_metrics.idle_steps++;
            m_robots[i].stuck_steps++;
        } else {
            m_robots[i].stuck_steps = 0;
        }
        m_robots[i].pos = intended[i];
        m_robots[i].steps_in_current_trip++;

        if (m_robots[i].pos == m_robots[i].destination) {
            m_metrics.destinations_reached++;
            m_metrics.total_trip_steps += static_cast<size_t>(m_robots[i].steps_in_current_trip);
            m_robots[i].steps_in_current_trip = 0;
            m_robots[i].destinations_remaining--;
            if (m_robots[i].destinations_remaining > 0) {
                m_robots[i].destination = assign_new_destination(m_robots[i].pos);
            }
        }
    }
}

bool Simulation::is_finished() const {
    return std::all_of(m_robots.begin(), m_robots.end(),
        [](const Robot& r) { return r.destinations_remaining <= 0; });
}

const Grid& Simulation::grid() const { return m_grid; }
const std::vector<Robot>& Simulation::robots() const { return m_robots; }
const Metrics& Simulation::metrics() const { return m_metrics; }
int Simulation::robot_count() const { return static_cast<int>(m_robots.size()); }

