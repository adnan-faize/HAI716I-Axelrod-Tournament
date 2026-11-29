#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <command.hpp>

// --- Abstract Command

void Command::print_shared_usage() const {
    std::cout <<
        "Shared options :\n"
        "  -n, --size <int>         Grid dimension (default : 10)\n"
        "  -r, --robots <int>       Number of robots (default : 20)\n"
        "  -d, --density <float>    Occupancy ratio in (0, 1) (mutually exclusive with --robots)\n"
        "  -g, --destinations <int> Destinations per robot (default : 10)\n"
        "  -t, --max-steps <int>    Maximum simulation steps (default : 5000)\n"
        "  -s, --seed <uint>        Random seed (default : 42)\n"
        "  -c, --conflict <mode>    Conflict policy : cancel | priority | random (default : priority)\n"
        "      --obstacles <float>  Obstacle ratio in [0.0, 0.8] (default : 0.0)\n"
        "      --cheaters <float>   Cheater ratio in [0.0, 1.0] (default : 0.0)\n"
        "  -o, --output <path>      Output CSV file path\n"
        "  -q, --quiet              Suppress verbose output\n"
        "  -h, --help               Show this help message\n"
        << std::endl;
}

Command::ParseResult Command::parse_arguments(int argc, char** argv, Config& cfg) const {
    optind = 1;

    std::string short_opts = "n:r:d:g:t:s:c:o:qh" + extra_short_options();

    std::vector<struct option> long_opts = {
        { "size",         required_argument, nullptr, 'n' },
        { "robots",       required_argument, nullptr, 'r' },
        { "density",      required_argument, nullptr, 'd' },
        { "destinations", required_argument, nullptr, 'g' },
        { "max-steps",    required_argument, nullptr, 't' },
        { "seed",         required_argument, nullptr, 's' },
        { "conflict",     required_argument, nullptr, 'c' },
        { "obstacles",    required_argument, nullptr, OPT_OBSTACLES },
        { "cheaters",     required_argument, nullptr, OPT_CHEATERS },
        { "output",       required_argument, nullptr, 'o' },
        { "quiet",        no_argument,       nullptr, 'q' },
        { "help",         no_argument,       nullptr, 'h' },
    };

    auto extra_long = extra_long_options();
    long_opts.insert(long_opts.end(), extra_long.begin(), extra_long.end());
    long_opts.push_back({ nullptr, 0, nullptr, 0 });

    int opt;
    while ((opt = getopt_long(argc, argv, short_opts.c_str(), long_opts.data(), nullptr)) != -1) {
        try {
            switch (opt) {
                case 'n': {
                    int val = std::stoi(optarg);
                    if (val < 0) { throw std::invalid_argument("--size must be non-negative"); }
                    cfg.size = static_cast<uint32_t>(val);
                    break;
                }
                case 'r':
                    cfg.robots = std::stoi(optarg);
                    break;
                case 'd':
                    cfg.density = std::stod(optarg);
                    break;
                case 'g':
                    cfg.destinations = std::stoi(optarg);
                    break;
                case 't':
                    cfg.max_steps = std::stoi(optarg);
                    break;
                case 's': {
                    unsigned long val = std::stoul(optarg);
                    cfg.seed = static_cast<uint32_t>(val);
                    break;
                }
                case 'c':
                    cfg.conflict = optarg;
                    break;
                case OPT_OBSTACLES:
                    cfg.obstacles = std::stod(optarg);
                    break;
                case OPT_CHEATERS:
                    cfg.cheaters = std::stod(optarg);
                    break;
                case 'o':
                    cfg.output = optarg;
                    break;
                case 'q':
                    cfg.quiet = true;
                    break;
                case 'h':
                    print_usage();
                    return ParseResult::HELP;
                case '?':
                    print_usage();
                    return ParseResult::ERROR;
                default:
                    if (!handle_option(opt, optarg, cfg)) {
                        print_usage();
                        return ParseResult::ERROR;
                    }
                    break;
            }
        } catch (const std::exception& e) {
            std::cerr << "Invalid argument: " << e.what() << std::endl;
            print_usage();
            return ParseResult::ERROR;
        }
    }

    if (!handle_positional_args(argc - optind, argv + optind, cfg)) {
        std::cerr << "Unexpected positional arguments." << std::endl;
        print_usage();
        return ParseResult::ERROR;
    }

    return ParseResult::OK;
}

int Command::run_command(int argc, char** argv, Config& cfg) const {
    ParseResult res = parse_arguments(argc, argv, cfg);
    if (res == ParseResult::HELP) { return EXIT_SUCCESS; }
    if (res == ParseResult::ERROR) { return EXIT_FAILURE; }

    try {
        cfg.validate(needs_robots());
        return execute(cfg);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}

// ---- Command Registry

std::map<std::string, const Command*>& CommandRegistry::commands() {
    static std::map<std::string, const Command*> map;
    return map;
}

bool CommandRegistry::register_command(Command* cmd) {
    auto [it, inserted] = commands().emplace(cmd->name(), cmd);
    return inserted;
}

const Command* CommandRegistry::find(const std::string& name) {
    auto it = commands().find(name);
    return it != commands().end() ? it->second : nullptr;
}

const std::map<std::string, const Command*>& CommandRegistry::all() {
    return commands();
}
