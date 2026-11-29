#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <command.hpp>
#include <output/console_output.hpp>
#include <output/csv_output.hpp>
#include <output/terminal_grid.hpp>
#include <simulation/law.hpp>
#include <simulation/simulation.hpp>

namespace {

    class RunCommand final : public Command {
        private:
            enum RunOptionCode : int {
                OPT_DELAY = OPT_SUBCOMMAND_START
            };

            mutable std::string m_law_name = "none";
            mutable int m_delay_ms = 50;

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
            { "law",   required_argument, nullptr, 'l' },
            { "delay", required_argument, nullptr, OPT_DELAY }
        };
    }

    bool RunCommand::handle_option(int opt, const char* optarg, Config& cfg) const {
        (void)cfg;
        switch (opt) {
            case 'l':
                m_law_name = optarg;
                return true;
            case OPT_DELAY: {
                int val = std::stoi(optarg);
                if (val < 0) { throw std::invalid_argument("--delay must be >= 0"); }
                m_delay_ms = val;
                return true;
            }
            default:
                return false;
        }
    }

    void RunCommand::print_usage() const {
        std::cout <<
            "Usage :\n"
            "  ./main run [options]\n"
            "\n"
            "Options :\n"
            "  -l, --law <name>         Social law : none | snake | vortex | roundabout (default : none)\n"
            "      --delay <ms>         Delay between frames in ms (default : 50)\n"
            "\n"
            << std::endl;
        print_shared_usage();
    }

    int RunCommand::execute(Config& cfg) const {
        const Law& law = LawRegistry::get(m_law_name);
        Simulation sim(cfg, law);

        TerminalGrid grid_view(cfg.quiet, m_delay_ms);
        grid_view.begin(sim, cfg, law);

        for (int t = 1; t <= cfg.max_steps && !sim.is_finished() && !grid_view.interrupted(); ++t) {
            sim.step();
            grid_view.update(sim, cfg, law, t);
        }

        grid_view.end();

        if (grid_view.interrupted()) {
            return 130;
        }

        if (!cfg.output.empty()) {
            SimulationRecord record = SimulationRecord::from_simulation(sim, cfg, law);
            if (!CsvOutput::export_run(record, cfg.output, true)) {
                return EXIT_FAILURE;
            }
            ConsoleOutput::print_export_confirmation(cfg.output, cfg.quiet);
        }

        return EXIT_SUCCESS;
    }

}
