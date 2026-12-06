#include "cli/cli.hpp"

#include <iostream>
#include <string_view>

namespace ht::cli {

    int version() {
        constexpr std::string_view version = R"(Help_Temp - Template Generator
Version: 1.0.0
Author : Xavi99
Website: https://github.com/Gag91/Help_Temp
This program is licensed under the MIT License. See "--license" for details.
)";
        std::cout << version << "\n";
        return 0;
    }

    int dump_version() {
        constexpr std::string_view dumpversion = "1.0.0";
        std::cout << dumpversion;
        return 0;
    }
} // namespace ht::cli