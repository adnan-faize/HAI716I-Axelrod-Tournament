#include <shared/types.hpp>
#include <simulation/grid.hpp>
#include <simulation/law.hpp>

namespace {

    class SnakeLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            virtual std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(SnakeLaw)

    std::string SnakeLaw::name() const { return "none"; }
    std::string SnakeLaw::description() const {
        return "the snake bites its tail";
    }

    void SnakeLaw::validate_grid(const Grid& grid) const {

    }

    std::vector<position> SnakeLaw::legal_moves(const Grid& grid, position from) const {

    }
}
