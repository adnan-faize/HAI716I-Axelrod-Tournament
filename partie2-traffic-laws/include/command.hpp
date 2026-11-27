#pragma once

#include <string>
#include <map>

#include <shared/config.hpp>

class Command {
    private:
        int parse_arguments(int argc, char** argv, Config& cfg);

    protected:
        enum SharedOptionCode : int {
            OPT_OBSTACLES = 256,
            OPT_CHEATERS = 257,
            OPT_SUBCOMMAND_START = 300
        };

        Command() = default;

        virtual int execute(Config& cfg) = 0;

        void print_shared_usage() const;
    public:
        virtual ~Command() = default;

        Command(const Command&) = delete;
        Command& operator = (const Command&) = delete;

        virtual std::string name() const = 0;
        virtual std::string description() const = 0;
        virtual void print_usage() const = 0;

        int run_command(int argc, char** argv, Config& cfg) const;
};

class CommandRegistry {
    private:
        static std::map<std::string, const Command*>& commands();

    public:
        CommandRegistry() = delete;

        static bool register_command(Command* cmd);
        static const Command* find(const std::string& name);
        static const std::map<std::string, const Command*>& all();
};

#define REGISTER_COMMAND(CommandClass)                   \
    const bool registered_##CommandClass = [] {          \
        static CommandClass inst;                        \
        return CommandRegistry::register_command(&inst); \
    }();
