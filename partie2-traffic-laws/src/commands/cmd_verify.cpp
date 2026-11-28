#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class VerifyCommand final : public Command {
        protected:
            int execute(Config& cfg) const override;

        public:
            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    REGISTER_COMMAND(VerifyCommand)

    // --- Command VERIFY

    std::string VerifyCommand::name() const { return "verify"; }
    std::string VerifyCommand::description() const {
        return "Run a single simulation instance.";
    }
    void VerifyCommand::print_usage() const {
        std::cout <<
            "\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int VerifyCommand::execute(Config& cfg) const {
        (void)cfg;
        // todo
        return EXIT_SUCCESS;
    }

}
