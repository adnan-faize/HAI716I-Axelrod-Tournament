#include <stdexcept>
#include <vector>

#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

namespace {

    class SnakeLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(SnakeLaw)

    std::string SnakeLaw::name() const { return "snake"; }

    std::string SnakeLaw::description() const {
        return "Hamiltonian cycle across the grid (requires even grid size).";
    }

    void SnakeLaw::validate_grid(const Grid& grid) const {
        if (grid.size() % 2 != 0) {
            throw std::invalid_argument("Law 'snake' requires an even grid size");
        }
    }

    std::vector<position> SnakeLaw::legal_moves(const Grid& grid, position from) const {
        std::vector<position> moves;
        const int n = grid.size();
        if (!grid.in_bounds(from) || grid.is_obstacle(from)) { return moves; }

        position next = from;
        if (from.x == 0 && from.y > 0) {
            next = { .x = 0, .y = from.y - 1 };
        } else if (from.y % 2 == 0) {
            if (from.x < n - 1) {
                next = { .x = from.x + 1, .y = from.y };
            } else {
                next = { .x = from.x, .y = from.y + 1 };
            }
        } else {
            if (from.x > 1) {
                next = { .x = from.x - 1, .y = from.y };
            } else if (from.y < n - 1) {
                next = { .x = from.x, .y = from.y + 1 };
            } else {
                next = { .x = 0, .y = from.y };
            }
        }

        if (grid.in_bounds(next) && !grid.is_obstacle(next)) {
            moves.push_back(next);
        }
        return moves;
    }

}
