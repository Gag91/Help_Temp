#include "cli/cli.hpp"
#include "template.hpp"
#include "utils.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct Options {
    bool help = false;
    bool license = false;
    bool version = false;
    bool dump_version = false;
    bool dry_run = false;
};

struct Flag {
    std::string_view shortName;
    std::string_view longName;
    bool Options::*field;
};

static constexpr std::array flags = {
    Flag{"-h", "--help", &Options::help},
    Flag{"-l", "--license", &Options::license},
    Flag{"-v", "--version", &Options::version},
    Flag{"-dp", "-dumpversion", &Options::dump_version},
    Flag{"-n", "--dry-run", &Options::dry_run},
};

int main(int argc, char *argv[]) {
    Options opts;
    std::vector<std::string> arguments;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];

        if (arg.empty() || arg.front() != '-') {
            arguments.emplace_back(arg);
            continue;
        }

        auto it = std::find_if(flags.begin(), flags.end(), [&](const Flag &f) {
            return arg == f.shortName || arg == f.longName;
        });

        if (it == flags.end()) {
            print_error("Unknown flag '" + std::string(arg) + "'. Use '--help' for available options.");
            return 1;
        }

        opts.*(it->field) = true;
    }

    if (argc < 2 || opts.help)
        return ht::cli::help();
    if (opts.license)
        return ht::cli::license();
    if (opts.version)
        return ht::cli::version();
    if (opts.dump_version)
        return ht::cli::dump_version();

    if (arguments.size() != 2) {
        print_error("Invalid number of arguments. Usage: ht <language> <project_name>");
        return 1;
    }

    const std::string language = to_lower(arguments[0]);
    const std::string name = to_lower(arguments[1]);

    if (language != "cpp" && language != "c") {
        print_error("Unsupported language: '" + language + "'");
        return 1;
    }

    const std::string src_ext = language;
    const std::string hdr_ext = (language == "cpp") ? "hpp" : "h";

    std::vector<std::filesystem::path> folders = {
        "src",
        "include",
        "build",
    };

    std::vector<std::filesystem::path> files = {
        "src/main." + src_ext,
        "include/" + name + "." + hdr_ext,
        "src/" + name + "." + src_ext,
        "HelpMake.txt",
        ".gitignore",
        "README.md",
    };

    if (opts.dry_run) {
        std::cout << "Dry run: no files or folders will be created.\n";
        std::cout << "Would create folders:\n";
        for (const std::filesystem::path &folder : folders)
            std::cout << "  - " << folder.string() << '\n';

        std::cout << "Would create files:\n";
        for (const std::filesystem::path &file : files)
            std::cout << "  - " << file.string() << '\n';
        return 0;
    }

    const std::string hm_content =
        "Output: app\n"
        "Includes {\n"
        "    include\n"
        "    .\n"
        "}\n"
        "\n"
        "InputFiles {\n"
        "    src/**/*." +
        src_ext + "\n"
                  "}\n";

    const std::string gitignore_content = R"(# Compiled Object, Header, & Linker Files
*.slo
*.lo
*.o
*.obj
*.gch
*.pch
*.ilk

# Debugger, Library, & Executable Artifacts
*.pdb
*.dwo
*.dSYM/
*.suo
*.idb
*.so
*.dylib
*.dll
*.so.*
*.lai
*.la
*.a
*.lib
*.exe
*.out
*.app
*.i*86
*.x86_64
*.hex
*.mod
*.smod

# Build & CMake Generated Directories
[Bb]uild/
[Bb]uild-*/
cmake-build-*/
[Dd]ebug/
[Dd]ebugPublic/
[Rr]elease/
[Rr]eleases/
x64/
x86/
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
Makefile
install_manifest.txt
compile_commands.json

# Temporary Files, Logs, & Package Managers
*.tmp
*.log
*.bak
*.swp
.cache/
vcpkg_installed/
Testing/
)";
    const std::string readme_content = "# " + name + "\n";

    Template project(language, folders, files);
    project.create_template();
    project.fill_file(files[3], hm_content.c_str());
    project.fill_file(files[4], gitignore_content.c_str());
    project.fill_file(files[5], readme_content.c_str());

    return 0;
}