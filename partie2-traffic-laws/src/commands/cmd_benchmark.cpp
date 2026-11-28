#include <cstdlib>
#include <iostream>

#include <command.hpp>

namespace {

    class BenchmarkCommand final : public Command {
        protected:
            int execute(Config& cfg) const override;

        public:
            std::string name() const override;
            std::string description() const override;
            void print_usage() const override;
    };

    REGISTER_COMMAND(BenchmarkCommand)

    // --- Command BENCHMARK

    std::string BenchmarkCommand::name() const { return "benchmark"; }
    std::string BenchmarkCommand::description() const {
        return "Run a single simulation instance.";
    }
    void BenchmarkCommand::print_usage() const {
        std::cout <<
            "\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int BenchmarkCommand::execute(Config& cfg) const {
        (void)cfg;
        // todo
        return EXIT_SUCCESS;
    }

}
