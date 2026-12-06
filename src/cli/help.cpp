#include "cli/cli.hpp"

#include <iostream>
#include <string_view>

namespace ht::cli {

    int help() {
        constexpr std::string_view text = R"(Help_Temp - A simple C/C++ project template generator
Usage: ht <language> <placeholder>
Supported languages:
    - cpp: C++ project template
    - c:   C project template

Options:
    -h, --help       Show this help message
    -n, --dry-run    Preview files and folders without creating them
    -l, --license    Show license information
    -v, --version    Show version information

Example:
    ht cpp my_project
    This will create a C++ project template with the placeholder 'my_project'.

    ht cpp my_project --dry-run
    This will preview the C++ project template without creating files.

License:
    MIT License
For more information, visit:
    https://github.com/Gag91/Help_Temp)";

        std::cout << text << "\n";
        return 0;
    }

} // namespace ht::cli
