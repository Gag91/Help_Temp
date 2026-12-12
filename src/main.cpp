#include "cli/cli.hpp"
#include "template.hpp"
#include "utils.hpp"

#include <array>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {

    struct Options {
        bool help = false;
        bool license = false;
        bool version = false;
        bool dump_version = false;
        bool dry_run = false;
        bool force = false;
        bool list = false;
        std::filesystem::path output_dir = ".";
        std::vector<std::string> arguments;
    };

    bool valid_project_name(std::string_view name) {
        if (name.empty() || name == "." || name == "..")
            return false;
        for (const unsigned char character : name) {
            if (!std::isalnum(character) && character != '_' && character != '-')
                return false;
        }
        return true;
    }

    std::vector<std::filesystem::path> expected_files(std::string_view type, std::string_view name) {
        if (type == "go" || type == "golang")
            return {"src/main.go", "HelpMake.txt", ".gitignore", "README.md"};
        if (type == "zig")
            return {"src/main.zig", "HelpMake.txt", ".gitignore", "README.md"};
        if (type == "python" || type == "python3" || type == "py") {
            std::string module = "project_";
            module += name;
            for (char &character : module) {
                if (character == '-')
                    character = '_';
            }
            return {"src/main.py", "src/" + module + ".py", "HelpMake.txt", ".gitignore", "README.md"};
        }
        if (type == "pawn")
            return {"src/" + std::string(name) + ".sma", "HelpMake.txt", ".gitignore", "README.md"};
        if (type == "raylib-c" || type == "raylibc")
            return {"src/main.c", "src/" + std::string(name) + ".c", "include/" + std::string(name) + ".h",
                    "HelpMake.txt", ".gitignore", "README.md"};
        if (type == "c")
            return {"src/main.c", "src/" + std::string(name) + ".c", "include/" + std::string(name) + ".h",
                    "HelpMake.txt", ".gitignore", "README.md"};
        return {"src/main.cpp", "src/" + std::string(name) + ".cpp", "include/" + std::string(name) + ".hpp",
                "HelpMake.txt", ".gitignore", "README.md"};
    }

    void print_templates() {
        std::cout << "Available templates:\n"
                  << "  cpp       Standard C++20\n"
                  << "  c         Standard C17\n"
                  << "  raylib    C++ with Raylib\n"
                  << "  raylib-c  C with Raylib\n"
                  << "  glfw      C++ with GLFW and OpenGL\n"
                  << "  sdl       C++ with SDL2\n"
                  << "  sdl3      C++ with SDL3\n"
                  << "  sfml      C++ with SFML 3\n"
                  << "  go        Go\n"
                  << "  python    Python\n"
                  << "  pawn      Pawn (AMX Mod X plugin)\n"
                  << "  zig       Zig\n";
    }

    bool parse_options(int argc, char *argv[], Options &options) {
        for (int index = 1; index < argc; ++index) {
            const std::string_view argument = argv[index];
            if (argument == "-h" || argument == "--help") {
                options.help = true;
            } else if (argument == "-l" || argument == "--license") {
                options.license = true;
            } else if (argument == "-v" || argument == "--version") {
                options.version = true;
            } else if (argument == "-dp" || argument == "-dumpversion" || argument == "--dump-version") {
                options.dump_version = true;
            } else if (argument == "-n" || argument == "--dry-run") {
                options.dry_run = true;
            } else if (argument == "-f" || argument == "--force") {
                options.force = true;
            } else if (argument == "--list") {
                options.list = true;
            } else if (argument == "-o" || argument == "--output") {
                if (index + 1 >= argc) {
                    print_error("Missing directory after '" + std::string(argument) + "'.");
                    return false;
                }
                options.output_dir = argv[++index];
            } else if (!argument.empty() && argument.front() == '-') {
                print_error("Unknown option '" + std::string(argument) + "'. Use '--help' for available options.");
                return false;
            } else {
                options.arguments.emplace_back(argument);
            }
        }
        return true;
    }
} // namespace

int main(int argc, char *argv[]) {
    Options options;
    if (!parse_options(argc, argv, options))
        return 2;

    if (options.help)
        return ht::cli::help();
    if (options.license)
        return ht::cli::license();
    if (options.version)
        return ht::cli::version();
    if (options.dump_version)
        return ht::cli::dump_version();
    if (options.list) {
        print_templates();
        return 0;
    }

    if (options.arguments.size() != 2) {
        print_error("Expected a template and project name. Run 'ht --help' for usage.");
        return 2;
    }

    const std::string type = to_lower(options.arguments[0]);
    const std::string project_name = options.arguments[1];
    if (!valid_project_name(project_name)) {
        print_error("Project names may contain only letters, numbers, underscores, and hyphens.");
        return 2;
    }

    auto project = makeTemplate(type, project_name);
    if (!project) {
        print_error("Unsupported template '" + type + "'. Run 'ht --list' to see available templates.");
        return 2;
    }

    const auto files = expected_files(type, project_name);
    if (options.dry_run) {
        std::cout << "Preview: " << project->name() << " project '" << project_name << "'\n"
                  << "Destination: " << options.output_dir.string() << "\n"
                  << "Directories:\n"
                  << "  - src\n"
                  << "  - build\n"
                  << "  - include\n"
                  << "Files:\n";
        for (const auto &file : files)
            std::cout << "  - " << file.string() << '\n';
        return 0;
    }

    if (!project->create_tree(options.output_dir) || !project->fill_files(options.output_dir, options.force))
        return 1;

    printCl(BRIGHT_GREEN, "Created ");
    printCl(CYAN, project->name());
    printCl(WHITE, " project ");
    printCl(BRIGHT_CYAN, "'" + project_name + "'");
    printCl(WHITE, " in ");
    printCl(BRIGHT_CYAN, options.output_dir.string());
    printlnCl(WHITE, ":");
    for (const auto &file : files) {
        printCl(WHITE, "  + ");
        printlnCl(GREEN, file.string());
    }

    std::cout << '\n';
    if (type == "python" || type == "python3" || type == "py") {
        printCl(YELLOW, "Run with Python: ");
        printlnCl(BRIGHT_WHITE, "python src/main.py");
    } else if (type == "pawn") {
        printCl(YELLOW, "Build with AMX Mod X: ");
        printlnCl(BRIGHT_WHITE, "amxxpc src/" + project_name + ".sma -iinclude -obuild/" + project_name + ".amxx");
    } else {
        printCl(YELLOW, "Build with HelpMake: ");
        printlnCl(BRIGHT_WHITE, "hm -b");
    }
    return 0;
}
