#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

namespace {

    class NoneLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(NoneLaw)

    std::string NoneLaw::name() const { return "none"; }

    std::string NoneLaw::description() const {
        return "No social law: robots take any shortest path.";
    }

    void NoneLaw::validate_grid(const Grid& grid) const {
        (void)grid;
    }

    std::vector<position> NoneLaw::legal_moves(const Grid& grid, position from) const {
        std::vector<position> moves;
        if (!grid.in_bounds(from) || grid.is_obstacle(from)) { return moves; }

        const position dirs[4] = {
            { -1,  0 },
            {  1,  0 },
            {  0, -1 },
            {  0,  1 }
        };

        for (const position& dir : dirs) {
            position next = {
                .x = from.x + dir.x,
                .y = from.y + dir.y
            };
            if (grid.in_bounds(next) && !grid.is_obstacle(next)) {
                moves.push_back(next);
            }
        }
        return moves;
    }

}
