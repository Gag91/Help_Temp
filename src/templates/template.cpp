#include "template.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

std::string Template::gitignore_for(std::string_view language) {
    if (language == "c")
        return R"(/build/
/cmake-build-*/
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
compile_commands.json
*.o
*.obj
*.a
*.lib
*.so
*.dll
*.dylib
*.exe
*.out
*.pdb
*.ilk
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    if (language == "cpp")
        return R"(/build/
/cmake-build-*/
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
compile_commands.json
*.o
*.obj
*.a
*.lib
*.so
*.dll
*.dylib
*.exe
*.out
*.pdb
*.ilk
*.gch
*.pch
*.gcda
*.gcno
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    if (language == "go")
        return R"(/build/
/bin/
/dist/
*.exe
*.test
*.out
coverage.*
*.coverprofile
*.prof
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    if (language == "python")
        return R"(/build/
/dist/
/.venv/
/venv/
/env/
/ENV/
__pycache__/
*.py[cod]
*$py.class
*.egg-info/
.eggs/
.pytest_cache/
.mypy_cache/
.ruff_cache/
.coverage*
htmlcov/
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    if (language == "zig")
        return R"(/build/
/zig-out/
/.zig-cache/
/zig-cache/
*.o
*.a
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    if (language == "pawn")
        return R"(/build/
*.amxx
*.amx
*.asm
*.lst
*.log
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
)";
    throw std::invalid_argument("No .gitignore is defined for language '" + std::string(language) + "'.");
}

bool Template::create_tree(const std::filesystem::path &root) const {
    for (const auto &folder : get_folders()) {
        std::error_code error;
        std::filesystem::create_directories(root / folder, error);
        if (error) {
            std::cerr << "Could not create directory '" << (root / folder).string() << "': " << error.message() << '\n';
            return false;
        }
    }
    return true;
}

bool Template::fill_files(const std::filesystem::path &root, bool overwrite) const {
    auto files = get_src_files();
    files.merge(get_txt_files());
    files.merge(get_hm_files());
    files.merge(get_git_files());

    if (!overwrite) {
        for (const auto &[path, content] : files) {
            (void)content;
            if (std::filesystem::exists(root / path)) {
                std::cerr << "Refusing to overwrite existing file '" << (root / path).string()
                          << "'. Use --force to replace it.\n";
                return false;
            }
        }
    }

    for (const auto &[path, content] : files) {
        const auto output_path = root / path;
        std::error_code error;
        if (!output_path.parent_path().empty())
            std::filesystem::create_directories(output_path.parent_path(), error);
        if (error) {
            std::cerr << "Could not create directory for '" << output_path.string() << "': " << error.message() << '\n';
            return false;
        }

        std::ofstream out(output_path);
        if (!out) {
            std::cerr << "Could not write file '" << output_path.string() << "'.\n";
            return false;
        }
        out << content;
        if (!out) {
            std::cerr << "Failed while writing file '" << output_path.string() << "'.\n";
            return false;
        }
    }
    return true;
}

std::unique_ptr<Template> makeTemplate(std::string_view name, std::string_view project_name) {
    if (name == "sdl")
        return makeSDLTemplate(project_name);
    if (name == "sfml")
        return makeSFMLTemplate(project_name);
    if (name == "raylib" || name == "raylib-cpp")
        return makeRaylibCppTemplate(project_name);
    if (name == "cpp" || name == "c++")
        return makeCppTemplate(project_name);
    if (name == "c")
        return makeCTemplate(project_name);
    if (name == "zig")
        return makeZigTemplate(project_name);
    if (name == "go" || name == "golang")
        return makeGoTemplate(project_name);
    if (name == "python" || name == "python3" || name == "py")
        return makePythonTemplate(project_name);
    if (name == "glfw" || name == "opengl")
        return makeGLFWTemplate(project_name);
    if (name == "raylib-c" || name == "raylibc")
        return makeRaylibCTemplate(project_name);
    if (name == "sdl3")
        return makeSDL3Template(project_name);
    if (name == "pawn")
        return makePawnTemplate(project_name);
    return nullptr;
}