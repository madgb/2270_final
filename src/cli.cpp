#include "cli.h"
#include "bloom_filter.h"

#include <fstream>
#include <string>
#include <iostream>

CLIOptions parse_arguments(int argc, char* argv[]) {
    CLIOptions options;

    if (argc < 2) {
        std::cerr << "Usage:\n"
                  << "  --load <filename>\n"
                  << "  --query <filename>\n"
                  << "  --benchmark\n";
        return options;
    }

    std::string mode_arg = argv[1];
    if (mode_arg == "--load" && argc >= 3) {
        options.mode = Mode::LOAD;
        options.filename = argv[2];
    } else if (mode_arg == "--query" && argc >= 3) {
        options.mode = Mode::QUERY;
        options.filename = argv[2];
    } else if (mode_arg == "--benchmark") {
        options.mode = Mode::BENCHMARK;
    } else {
        std::cerr << "Invalid arguments.\n";
    }

    return options;
}

void execute_cli(const CLIOptions& options) {
    static BloomFilter filter(10000, 3);

    switch (options.mode) {
        case Mode::LOAD: {
            std::cout << "Loading blacklist from: " << options.filename << "\n";
            std::ifstream file(options.filename);
            std::string line;
            while (std::getline(file, line)) {
                filter.insert(line);
            }
            std::cout << "Blacklist loaded.\n";
            break;
        }
        case Mode::QUERY: {
            std::cout << "Querying from: " << options.filename << "\n";
            std::ifstream file(options.filename);
            std::string line;
            while (std::getline(file, line)) {
                bool result = filter.possibly_contains(line);
                std::cout << line << ": " << (result ? "maybe" : "no") << "\n";
            }
            break;
        }
        case Mode::BENCHMARK: {
            std::cout << "[Benchmark] (Placeholder)\n";
            break;
        }
        default:
            std::cerr << "No valid operation mode selected.\n";
            break;
    }
}
