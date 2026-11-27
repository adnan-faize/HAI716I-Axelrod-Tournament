#include <command.hpp>

// --- Abstract Command

int Command::run_command(int argc, char** argv) {

}

// ---- Command Registry

std::map<std::string, Command*>& CommandRegistry::commands() {
    static std::map<std::string, Command*> map;
    return map;
}

bool CommandRegistry::registerCommand(Command* cmd) {
    auto [it, inserted] = commands().emplace(cmd->name(), cmd);
    return inserted;
}

Command* CommandRegistry::find(const std::string& name) {
    auto it = commands().find(name);
    return it != commands().end() ? it->second : nullptr;
}

const std::map<std::string, Command*>& CommandRegistry::all() {
    return commands();
}
