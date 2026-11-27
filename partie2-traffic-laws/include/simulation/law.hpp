#pragma once

#include <string>
#include <vector>
#include <map>

#include <shared/types.hpp>
#include <simulation/grid.hpp>

class Law {
    protected:
        Law() = default;

    public:
        virtual ~Law() = default;

        Law(const Law&) = delete;
        Law& operator = (const Law&) = delete;

        virtual std::string name() const = 0;
        virtual std::string description() const = 0;

        virtual void validate_grid(const Grid& grid) const = 0;

        virtual std::vector<position> legal_moves(const Grid& grid, position from) const = 0;

        // TODO : complete

};

class LawRegistry {
    private:
        static std::map<std::string, const Law*>& laws();

    public:
        LawRegistry() = delete;

        static bool register_law(const Law* law);
        static const Law& get(const std::string& name);
        static const std::map<std::string, const Law*>& all();
};

#define REGISTER_LAW(LawClass)                   \
    const bool registered_##LawClass = [] {      \
        static LawClass inst;                    \
        return LawRegistry::register_law(&inst); \
    }();
