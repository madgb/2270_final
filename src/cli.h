#ifndef CLI_H
#define CLI_H

#include <string>

enum class Mode {
    LOAD,
    QUERY,
    BENCHMARK,
    INVALID
};

struct CLIOptions {
    Mode mode = Mode::INVALID;
    std::string filename;
};

CLIOptions parse_arguments(int argc, char* argv[]);
void execute_cli(const CLIOptions& options);

#endif
