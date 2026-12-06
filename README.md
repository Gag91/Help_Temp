# Help_Template

Help_Template create a project template for C/C++.

## Usage

```powershell
ht cpp generator
ht c calculator

ht --help
ht --version
ht --license
ht -dumpversion
ht --dry-run
```

## Created directories
- src
- include
- build

## Created files
- src/main.cpp
- src/`<project>.c(pp)`
- include/`<project>.h(pp)`
- .gitignore
- README.md

## Build
### Requirements
- C++17 Compiler

### HelpMake
```bash
hm -b
```
### Manual
```bash
g++ src/*.cpp -Iinclude
```

## License
MIT License. see LICENSE for details.