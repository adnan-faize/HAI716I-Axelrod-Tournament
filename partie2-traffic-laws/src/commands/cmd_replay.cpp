#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class ReplayCommand final : public Command {
        protected:
            int execute(Config& cfg) const override;

        public:
            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    REGISTER_COMMAND(ReplayCommand)

    // --- Command REPLAY

    std::string ReplayCommand::name() const { return "replay"; }
    std::string ReplayCommand::description() const {
        return "Run a single simulation instance.";
    }
    void ReplayCommand::print_usage() const {
        std::cout <<
            "\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int ReplayCommand::execute(Config& cfg) const {
        (void)cfg;
        // todo
        return EXIT_SUCCESS;
    }

}
