#include <stdexcept>

#include <simulation/law.hpp>

// --- Abstract Law



// --- Law Registry

std::map<std::string, const Law*>& LawRegistry::laws() {
    static std::map<std::string, const Law*> map;
    return map;
}

bool LawRegistry::register_law(const Law* law) {
    auto [it, inserted] = laws().emplace(law->name(), law);
    return inserted;
}

const Law& LawRegistry::get(const std::string& name) {
    auto it = laws().find(name);
    if (it == laws().end()) { throw std::invalid_argument("Unknown social law : '" + name + "'"); }
    return *(it->second);
}

const std::map<std::string, const Law*>& LawRegistry::all() {
    return laws();
}
