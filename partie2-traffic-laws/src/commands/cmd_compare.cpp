#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class CompareCommand final : public Command {
        protected:
            int execute(Config& cfg) const override;

        public:
            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    REGISTER_COMMAND(CompareCommand)

    // --- Command COMPARE

    std::string CompareCommand::name() const { return "compare"; }
    std::string CompareCommand::description() const {
        return "Run a single simulation instance.";
    }
    void CompareCommand::print_usage() const {
        std::cout <<
            "\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int CompareCommand::execute(Config& cfg) const {
        (void)cfg;
        // todo
        return EXIT_SUCCESS;
    }

}
