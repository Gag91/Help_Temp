# HelpTemp

HelpTemp generates project templates for C, C++, Raylib, GLFW/OpenGL, SDL2,
SDL3, SFML, Go, Python, Pawn, and Zig. C and C++ projects are split into
a small entry point, a project-specific source/header pair, and a HelpMake
build configuration.

## Usage

```bash
ht <template> <project_name> [options]
```

Examples:

```bash
ht cpp generator
ht c calculator --output examples/calculator
ht raylib my_game --dry-run
ht python my_script
ht pawn my_gamemode
ht --list
```

Options:

- `-h`, `--help`: show command help
- `--list`: list supported templates
- `-o`, `--output DIR`: choose a destination directory (default: current directory)
- `-n`, `--dry-run`: preview the files and folders without creating them
- `-f`, `--force`: overwrite generated files that already exist
- `-v`, `--version`: show the version
- `-l`, `--license`: show the license
- `-dp`, `--dump-version`: print only the version

## Generated C/C++ layout

```txt
src/
  main.cpp       # main.c for C
  <name>.cpp     # <name>.c for C
include/
  <name>.hpp     # <name>.h for C
build/
HelpMake.txt
.gitignore
README.md
```

For templates supported by HelpMake, build with:

```bash
hm -b
```

Pawn projects generate AMX Mod X plugins. Install `amxxpc` and the AMX Mod X
include files, then build directly with:

```bash
amxxpc src/<project_name>.sma -iinclude -obuild/<project_name>.amxx
```

HelpMake's generic compile/link flow does not support `amxxpc`.

## Build HelpTemp

HelpTemp itself builds with a C++20 compiler and HelpMake:

```bash
hm -b
```

## License

MIT. See [LICENSE](LICENSE).
