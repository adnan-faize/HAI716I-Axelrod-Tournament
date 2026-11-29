#pragma once

#include <chrono>
#include <csignal>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

#include <shared/config.hpp>
#include <simulation/law.hpp>
#include <simulation/simulation.hpp>

class TerminalGrid {
    private:
        enum class CellKind : uint8_t { EMPTY, OBSTACLE, ROBOT, CHEATER };

        inline static volatile std::sig_atomic_t s_interrupted = 0;

        static void handle_signal(int sig) {
            (void)sig;
            s_interrupted = 1;
            const char show_cursor[] = "\033[?25h";
            [[maybe_unused]] ssize_t n = ::write(STDOUT_FILENO, show_cursor, sizeof(show_cursor) - 1);
        }

        bool m_enabled;
        int m_delay_ms;
        int m_n = 0;
        bool m_started = false;
        int m_grid_start_row = 0;
        int m_results_start_row = 0;
        int m_bottom_row = 0;
        int m_cursor_row = 0;
        void (*m_prev_sigint)(int) = SIG_DFL;
        void (*m_prev_sigterm)(int) = SIG_DFL;
        std::vector<CellKind> m_prev_cells;
        std::vector<std::string> m_prev_results;

        void move_to(int target_row, int target_col_1based) {
            if (target_row < m_cursor_row) {
                std::cout << "\033[" << (m_cursor_row - target_row) << "A";
            } else if (target_row > m_cursor_row) {
                std::cout << "\033[" << (target_row - m_cursor_row) << "B";
            }
            std::cout << "\033[" << target_col_1based << "G";
            m_cursor_row = target_row;
        }

        static std::string render_cell(CellKind kind) {
            switch (kind) {
                case CellKind::OBSTACLE: return "\033[90m#\033[0m";
                case CellKind::ROBOT:    return "\033[36mR\033[0m";
                case CellKind::CHEATER:  return "\033[31mC\033[0m";
                case CellKind::EMPTY:    return "\033[2m.\033[0m";
            }
            return ".";
        }

        static std::vector<CellKind> snapshot(const Simulation& sim) {
            const Grid& g = sim.grid();
            const int n = g.size();
            std::vector<CellKind> cells(n * n, CellKind::EMPTY);

            for (int i = 0; i < n * n; ++i) {
                if (g.is_obstacle(g.from_index(i))) {
                    cells[i] = CellKind::OBSTACLE;
                }
            }
            for (const Robot& r : sim.robots()) {
                if (r.destinations_remaining > 0) {
                    cells[g.to_index(r.pos)] = r.is_cheater ? CellKind::CHEATER : CellKind::ROBOT;
                }
            }
            return cells;
        }

        static std::vector<std::string> format_results(const Simulation& sim, const Config& cfg, int step) {
            const Metrics& m = sim.metrics();
            const int total_target = sim.robot_count() * cfg.destinations;
            std::ostringstream avg_ss;
            avg_ss << std::fixed << std::setprecision(2) << m.average_steps_per_trip();

            return {
                "Step                 : " + std::to_string(step) + " / " + std::to_string(cfg.max_steps),
                "Total conflicts      : " + std::to_string(m.total_conflicts),
                "Destinations reached : " + std::to_string(m.destinations_reached) + " / " + std::to_string(total_target),
                "Avg steps per trip   : " + avg_ss.str(),
                "Idle steps           : " + std::to_string(m.idle_steps)
            };
        }

    public:
        TerminalGrid(bool quiet, int delay_ms = 50)
            : m_enabled(!quiet), m_delay_ms(delay_ms) {}

        ~TerminalGrid() {
            end();
        }

        TerminalGrid(const TerminalGrid&) = delete;
        TerminalGrid& operator = (const TerminalGrid&) = delete;

        bool interrupted() const {
            return s_interrupted != 0;
        }

        void begin(const Simulation& sim, const Config& cfg, const Law& law) {
            if (!m_enabled || m_started) { return; }

            s_interrupted = 0;
            m_prev_sigint = std::signal(SIGINT, handle_signal);
            m_prev_sigterm = std::signal(SIGTERM, handle_signal);

            m_n = sim.grid().size();
            m_prev_cells = snapshot(sim);
            m_prev_results = format_results(sim, cfg, 0);

            // Hide cursor while animating
            std::cout << "\033[?25l";

            int row = 0;

            // Config block above the grid (4 lines)
            std::cout << std::fixed << std::setprecision(2)
                      << "=== Simulation Config ===\n"
                      << "Law: " << law.name()
                      << " | Grid: " << cfg.size << "x" << cfg.size
                      << " | Robots: " << sim.robot_count()
                      << " | Dest/robot: " << cfg.destinations
                      << " | Max steps: " << cfg.max_steps << "\n"
                      << "Seed: " << cfg.seed
                      << " | Conflict: " << cfg.conflict
                      << " | Obstacles: " << cfg.obstacles
                      << " | Cheaters: " << cfg.cheaters << "\n"
                      << "-------------------------\n";
            row += 4;

            // Top border
            std::cout << "┌" << std::string(2 * m_n + 1, '-') << "┐\n";
            row += 1;

            m_grid_start_row = row;
            for (int y = 0; y < m_n; ++y) {
                std::cout << "│ ";
                for (int x = 0; x < m_n; ++x) {
                    int idx = sim.grid().to_index({ .x = x, .y = y });
                    std::cout << render_cell(m_prev_cells[idx]) << " ";
                }
                std::cout << "│\n";
                row += 1;
            }

            // Bottom border + legend
            std::cout << "└" << std::string(2 * m_n + 1, '-') << "┘\n";
            std::cout << "\033[36mR\033[0m=robot  \033[31mC\033[0m=cheater  \033[90m#\033[0m=obstacle  \033[2m.\033[0m=empty\n";
            std::cout << "=== Results =============\n";
            row += 3;

            m_results_start_row = row;
            for (const std::string& line : m_prev_results) {
                std::cout << line << "\n";
                row += 1;
            }

            std::cout << std::flush;
            m_bottom_row = row;
            m_cursor_row = row;
            m_started = true;
        }

        void update(const Simulation& sim, const Config& cfg, const Law& law, int step) {
            if (!m_enabled || interrupted()) { return; }
            if (!m_started) {
                begin(sim, cfg, law);
                return;
            }

            std::vector<CellKind> curr_cells = snapshot(sim);
            const Grid& g = sim.grid();
            for (int y = 0; y < m_n; ++y) {
                for (int x = 0; x < m_n; ++x) {
                    int idx = g.to_index({ .x = x, .y = y });
                    if (curr_cells[idx] != m_prev_cells[idx]) {
                        move_to(m_grid_start_row + y, 3 + 2 * x);
                        std::cout << render_cell(curr_cells[idx]);
                        m_prev_cells[idx] = curr_cells[idx];
                    }
                }
            }

            std::vector<std::string> curr_results = format_results(sim, cfg, step);
            for (size_t i = 0; i < curr_results.size(); ++i) {
                if (curr_results[i] != m_prev_results[i]) {
                    move_to(m_results_start_row + static_cast<int>(i), 1);
                    std::cout << "\033[K" << curr_results[i];
                    m_prev_results[i] = std::move(curr_results[i]);
                }
            }

            move_to(m_bottom_row, 1);
            std::cout << std::flush;

            if (m_delay_ms > 0 && !interrupted()) {
                std::this_thread::sleep_for(std::chrono::milliseconds(m_delay_ms));
            }
        }

        void end() {
            if (!m_started) { return; }
            move_to(m_bottom_row, 1);
            std::cout << "\033[?25h" << std::flush;
            std::signal(SIGINT, m_prev_sigint);
            std::signal(SIGTERM, m_prev_sigterm);
            m_started = false;
        }
};
