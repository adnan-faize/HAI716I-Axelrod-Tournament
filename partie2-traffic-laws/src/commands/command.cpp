#include <cstdlib>

#include <command.hpp>

// --- Abstract Command

void Command::print_shared_usage() const {

}

void Command::print_usage() const {

}

int Command::parse_arguments(int argc, char** argv, Config& cfg) {

}

int Command::run_command(int argc, char** argv, Config& cfg) const {
    
    return EXIT_SUCCESS;
}

// ---- Command Registry

std::map<std::string, const Command*>& CommandRegistry::commands() {
    static std::map<std::string, const Command*> map;
    return map;
}

bool CommandRegistry::register_command(Command* cmd) {
    auto [it, inserted] = commands().emplace(cmd->name(), cmd);
    return inserted;
}

const Command* CommandRegistry::find(const std::string& name) {
    auto it = commands().find(name);
    return it != commands().end() ? it->second : nullptr;
}

const std::map<std::string, const Command*>& CommandRegistry::all() {
    return commands();
}
