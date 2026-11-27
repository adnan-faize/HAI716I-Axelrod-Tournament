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
            "Usage : \n"
            "  ./main run [options]\n"
            "\n"
            "Options : \n"
            "  -l, --law <name> Social law : none | snake | ...\n"
            "  -n, --size <int> Grid dimension (default : 10)\n"
            "  -r, --robots <int> Number of robots (default : 20)\n"
            "  -d, --density <float> Occupancy ratio int (0, 1) (mutually exclusive with --robots)\n"
            "  -t, --steps <int> Simulation duration (default : 1000)\n"
            "  -s, --seed <uint> "
            ""
            << std::endl;
        print_shared_usage();
    }

    int RunCommand::execute(Config& cfg) {
        // todo
        return EXIT_SUCCESS;
    }

}
