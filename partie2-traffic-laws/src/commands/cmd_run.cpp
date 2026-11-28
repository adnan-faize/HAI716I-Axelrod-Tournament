#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include <command.hpp>
#include <simulation/law.hpp>
#include <simulation/simulation.hpp>

namespace {

    class RunCommand final : public Command {
        private:
            mutable std::string m_law_name = "none";

        protected:
            std::string extra_short_options() const override;
            std::vector<struct option> extra_long_options() const override;
            bool handle_option(int opt, const char* optarg, Config& cfg) const override;
            int execute(Config& cfg) const override;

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

    std::string RunCommand::extra_short_options() const {
        return "l:";
    }

    std::vector<struct option> RunCommand::extra_long_options() const {
        return {
            { "law", required_argument, nullptr, 'l' }
        };
    }

    bool RunCommand::handle_option(int opt, const char* optarg, Config& cfg) const {
        (void)cfg;
        if (opt == 'l') {
            m_law_name = optarg;
            return true;
        }
        return false;
    }

    void RunCommand::print_usage() const {
        std::cout <<
            "Usage :\n"
            "  ./main run [options]\n"
            "\n"
            "Options :\n"
            "  -l, --law <name>         Social law : none | snake (default : none)\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int RunCommand::execute(Config& cfg) const {
        const Law& law = LawRegistry::get(m_law_name);
        Simulation sim(cfg, law);

        for (int t = 0; t < cfg.steps; ++t) {
            sim.step();
        }

        const Metrics& m = sim.metrics();
        const int n_robots = sim.robot_count();

        if (!cfg.quiet) {
            std::cout << std::fixed << std::setprecision(2)
                << "=== Simulation Results ===\n"
                << "Law                  : " << law.name() << "\n"
                << "Grid size            : " << cfg.size << "x" << cfg.size << "\n"
                << "Robots               : " << n_robots << "\n"
                << "Steps                : " << cfg.steps << "\n"
                << "Seed                 : " << cfg.seed << "\n"
                << "Conflict policy      : " << cfg.conflict << "\n"
                << "Obstacles ratio      : " << cfg.obstacles << "\n"
                << "Cheaters ratio       : " << cfg.cheaters << "\n"
                << "--------------------------\n"
                << "Total conflicts      : " << m.total_conflicts << "\n"
                << "Destinations reached : " << m.destinations_reached << "\n"
                << "Avg steps per trip   : " << m.average_steps_per_trip() << "\n"
                << "Idle steps           : " << m.idle_steps << "\n";
        }

        if (!cfg.output.empty()) {
            const bool write_header = !std::filesystem::exists(cfg.output) ||
                                      std::filesystem::file_size(cfg.output) == 0;
            std::ofstream out(cfg.output, std::ios::app);
            if (!out) {
                std::cerr << "Failed to open output file: " << cfg.output << std::endl;
                return EXIT_FAILURE;
            }
            if (write_header) {
                out << "law,size,robots,steps,seed,conflict,obstacles,cheaters,"
                       "total_conflicts,destinations_reached,avg_steps_per_trip,idle_steps\n";
            }
            out << law.name() << ","
                << cfg.size << ","
                << n_robots << ","
                << cfg.steps << ","
                << cfg.seed << ","
                << cfg.conflict << ","
                << cfg.obstacles << ","
                << cfg.cheaters << ","
                << m.total_conflicts << ","
                << m.destinations_reached << ","
                << m.average_steps_per_trip() << ","
                << m.idle_steps << "\n";
        }

        return EXIT_SUCCESS;
    }

}
