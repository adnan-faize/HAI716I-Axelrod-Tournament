#include <algorithm>
#include <stdexcept>
#include <vector>

#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

namespace {

    class RoundaboutLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(RoundaboutLaw)

    std::string RoundaboutLaw::name() const { return "roundabout"; }

    std::string RoundaboutLaw::description() const {
        return "2x2 clockwise micro-roundabouts with one-way inter-block exits (even grid size).";
    }

    void RoundaboutLaw::validate_grid(const Grid& grid) const {
        if (grid.size() % 2 != 0) {
            throw std::invalid_argument("Law 'roundabout' requires an even grid size");
        }
    }

    std::vector<position> RoundaboutLaw::legal_moves(const Grid& grid, position from) const {
        std::vector<position> moves;
        if (!grid.in_bounds(from) || grid.is_obstacle(from)) { return moves; }

        auto add_if_free = [&](position p) {
            if (grid.in_bounds(p) && !grid.is_obstacle(p)) {
                if (std::find(moves.begin(), moves.end(), p) == moves.end()) {
                    moves.push_back(p);
                }
            }
        };

        const int x = from.x;
        const int y = from.y;
        const bool even_x = (x % 2 == 0);
        const bool even_y = (y % 2 == 0);

        // Inside each 2x2 block: clockwise circulation
        // Plus one-way exit into the adjacent 2x2 block:
        //   (even_x, even_y) -> Right (in-block), Up    (exit)
        //   (odd_x,  even_y) -> Down  (in-block), Right (exit)
        //   (odd_x,  odd_y)  -> Left  (in-block), Down  (exit)
        //   (even_x, odd_y)  -> Up    (in-block), Left  (exit)
        if (even_x && even_y) {
            add_if_free({ x + 1, y });
            add_if_free({ x, y - 1 });
        } else if (!even_x && even_y) {
            add_if_free({ x, y + 1 });
            add_if_free({ x + 1, y });
        } else if (!even_x && !even_y) {
            add_if_free({ x - 1, y });
            add_if_free({ x, y + 1 });
        } else {
            add_if_free({ x, y - 1 });
            add_if_free({ x - 1, y });
        }

        // Obstacle detour fallback: if both preferred moves are blocked, allow free orthogonal neighbors
        if (moves.empty()) {
            const position dirs[4] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
            for (const position& d : dirs) {
                add_if_free({ x + d.x, y + d.y });
            }
        }

        return moves;
    }

}

