#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class RunCommand final : public Command {
        private:
            RunCommand() = default;

        protected:
            int execute(Config& cfg) override;

        public:
            RunCommand(const RunCommand&) = delete;
            RunCommand& operator=(const RunCommand&) = delete;

            static RunCommand& instance();

            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    const bool registered = CommandRegistry::register_command(&RunCommand::instance());

    // --- Command RUN

    RunCommand& RunCommand::instance() {
        static RunCommand cmd;
        return cmd;
    }

    std::string RunCommand::name() const { return "run"; }
    std::string RunCommand::description() const {
        return "Run a single simulation instance.";
    }
    void RunCommand::print_usage() const {
        std::cout << "usage" << std::endl;
        print_shared_usage();
    }

    int RunCommand::execute(Config& cfg) {

        return EXIT_SUCCESS;
    }

}
