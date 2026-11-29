#include <algorithm>
#include <stdexcept>
#include <vector>

#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

namespace {

    class VortexLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(VortexLaw)

    std::string VortexLaw::name() const { return "vortex"; }

    std::string VortexLaw::description() const {
        return "Concentric alternating rings (CW/CCW) with cardinal radial bridges.";
    }

    void VortexLaw::validate_grid(const Grid& grid) const {
        if (grid.size() < 4) {
            throw std::invalid_argument("Law 'vortex' requires grid size >= 4");
        }
    }

    std::vector<position> VortexLaw::legal_moves(const Grid& grid, position from) const {
        std::vector<position> moves;
        const int n = grid.size();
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
        const int r = std::min({ x, y, n - 1 - x, n - 1 - y });
        const int max_x = n - 1 - r;
        const int max_y = n - 1 - r;
        const bool clockwise = (r % 2 == 0);

        // 1. Tangential move along the current ring r
        if (r < max_x && r < max_y) {
            if (clockwise) {
                if (y == r && x < max_x)      { add_if_free({ x + 1, y }); }
                else if (x == max_x && y < max_y) { add_if_free({ x, y + 1 }); }
                else if (y == max_y && x > r)     { add_if_free({ x - 1, y }); }
                else if (x == r && y > r)         { add_if_free({ x, y - 1 }); }
            } else {
                if (y == r && x > r)          { add_if_free({ x - 1, y }); }
                else if (x == r && y < max_y)     { add_if_free({ x, y + 1 }); }
                else if (y == max_y && x < max_x) { add_if_free({ x + 1, y }); }
                else if (x == max_x && y > r)     { add_if_free({ x, y - 1 }); }
            }
        }

        // 2. Radial bridges for strong connectivity
        const int mid = n / 2;
        if (x == mid) {
            if (y < mid)      { add_if_free({ x, y + 1 }); } // inward from top
            else if (y > mid) { add_if_free({ x, y - 1 }); } // inward from bottom
            else if (n % 2 == 1) {
                // Odd grid center: allow stepping outward on y == mid
                add_if_free({ x - 1, y });
                add_if_free({ x + 1, y });
            }
        }
        if (y == mid) {
            if (x < mid)      { add_if_free({ x - 1, y }); } // outward to left
            else if (x >= mid && n % 2 == 0) { add_if_free({ x + 1, y }); } // outward to right (even)
            else if (x > mid && n % 2 == 1)  { add_if_free({ x + 1, y }); } // outward to right (odd)
        }

        // 3. Obstacle detour fallback: if law edges are all blocked, allow free orthogonal neighbors
        if (moves.empty()) {
            const position dirs[4] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
            for (const position& d : dirs) {
                add_if_free({ x + d.x, y + d.y });
            }
        }

        return moves;
    }

}

