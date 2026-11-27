#include <stdexcept>

#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>
#include <vector>

namespace {

    class SnakeLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(SnakeLaw)

    std::string SnakeLaw::name() const { return "none"; }
    std::string SnakeLaw::description() const {
        return "the snake bites its tail";
    }

    void SnakeLaw::validate_grid(const Grid& grid) const {
        if (grid.size() % 2 != 0) {
            throw std::invalid_argument("Law snake requires an even grid size");
        }
    }

    std::vector<position> SnakeLaw::legal_moves(const Grid& grid, position from) const {
        std::vector<position> moves;
        const int n = grid.size();
        if (!grid.in_bounds(from) || grid.is_obstacle(from)) { return moves; }
        position next = from;
        if (from.x == 0 && from.y > 0) {
            // TODO : complete
        }
        return moves;
    }
}
