#include <iostream>
#include <cstdlib>

#include <getopt.h>

#include <shared/config.hpp>
#include <command.hpp>

const char* short_options = "+qh";
const struct option long_options[] = {
    { "quiet", no_argument, nullptr, 'q' },
    { "help" , no_argument, nullptr, 'h' },
    { nullptr, 0          , nullptr,  0  }
};

void help() {
    std::cout <<
        "Usage :                     \n"
        "  ./main <command> [options]\n"
        "                            \n"
        "Commands :                    "
        << std::endl;

    for (const auto& [cmd_name, cmd] : CommandRegistry::all()) {
        std::cout << cmd_name << "\t\t" << cmd->description() << std::endl;
    }

    std::cout <<
        "                                                         \n"
        "General options :                                        \n"
        "  -q, --quiet                                            \n"
        "  -h, --help                                             \n"
        "                                                         \n"
        "Run './main <command> --help' for command-specific options."
        << std::endl;
}

int main(int argc, char** argv) {
    Config cfg;

    int opt;
    while ((opt = getopt_long(argc, argv, short_options, long_options, nullptr)) != -1) {
        switch (opt) {
            case 'q': cfg.quiet = true; break;
            case 'h': help();           return EXIT_SUCCESS;
            case '?':                   [[fallthrough]];
            default : help();           return EXIT_FAILURE;
        }
    }

    if (optind >= argc) { help(); return EXIT_FAILURE; }

    std::string cmd_name = argv[optind];
    const Command* cmd = CommandRegistry::find(cmd_name);
    if (!cmd) {
        std::cerr << "Unknown command : '" << cmd_name << "'. Run './main --help' to list commands." << std::endl;
        return EXIT_FAILURE;
    }

    return cmd->run_command(argc - optind, argv + optind, cfg);
}
