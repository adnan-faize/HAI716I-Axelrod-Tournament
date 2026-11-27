#pragma once

#include <string>
#include <map>

class Command {
    private:
        
    
    protected:
        enum SharedOptionCode : int {
            OPT_
        };



        
    public:
        virtual ~Command() = default;

        virtual std::string name() const = 0;
        virtual std::string description() const = 0;
        virtual void help() const = 0;

        virtual int run_command(int argc, char** argv);
};

class CommandRegistry {
    private:
        static std::map<std::string, Command*>& commands();

    public:
        CommandRegistry() = delete;

        static bool registerCommand(Command* cmd);
        static Command* find(const std::string& name);
        static const std::map<std::string, Command*>& all();
};
