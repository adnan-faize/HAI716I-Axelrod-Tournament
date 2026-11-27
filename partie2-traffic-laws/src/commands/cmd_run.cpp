#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class RunCommand final : public Command {
        protected:
            int execute(Config& cfg) override;

        public:
            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    REGISTER_COMMAND(RunCommand)

    // --- Command RUN

    std::string RunCommand::name() const { return "run"; }
    std::string RunCommand::description() const {
        return "Run a single simulation instance.";
    }
    void RunCommand::print_usage() const {
        std::cout <<
            "\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int RunCommand::execute(Config& cfg) {

        return EXIT_SUCCESS;
    }

}
