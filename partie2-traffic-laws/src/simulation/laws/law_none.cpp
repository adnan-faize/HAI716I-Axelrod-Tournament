

#include "shared/types.hpp"
#include "simulation/grid.hpp"
#include <simulation/law.hpp>

namespace {

    class NoneLaw final : public Law {
        public:
            std::string name() const override;
            std::string description() const override;

            void validate_grid(const Grid& grid) const override;

            virtual std::vector<position> legal_moves(const Grid& grid, position from) const override;
    };

    REGISTER_LAW(NoneLaw)

    std::string NoneLaw::name() const { return "none"; }
    std::string NoneLaw::description() const {
        return "anarchy";
    }

    void NoneLaw::validate_grid(const Grid& grid) const {

    }

    std::vector<position> NoneLaw::legal_moves(const Grid& grid, position from) const {

    }
}
