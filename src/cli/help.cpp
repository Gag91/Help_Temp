#include "cli/cli.hpp"

#include <iostream>
#include <string_view>

namespace ht::cli {

    int help() {
        constexpr std::string_view text = R"(HelpTemp - project template generator
Usage: ht <template> <project_name> [options]

Options:
    -h, --help          Show this help message
        --list          List available templates
    -o, --output DIR    Write the project into DIR (default: current directory)
    -n, --dry-run       Preview files and directories without creating them
    -f, --force         Replace generated files that already exist
    -l, --license       Show license information
    -v, --version       Show version information
    -dp, --dump-version Print only the version

Example:
    ht cpp my_game
    ht raylib my_game --output examples/my_game
    ht cpp my_game --dry-run

Templates: cpp, c, raylib, raylib-c, glfw, sdl, sdl3, sfml, go, python,
           pawn, zig
Generated C and C++ projects include src/main, src/<name>, include/<name>,
build/ and configuration, README, and .gitignore files.)";

        std::cout << text << "\n";
        return 0;
    }

} // namespace ht::cli
