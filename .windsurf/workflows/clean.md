---
description: Clean build artifacts and reset the project
---

# Clean Project

This workflow removes build artifacts and resets the project to a clean state.

## Usage
Run `/clean` to remove all build directories, or specify a configuration:
- `/clean` - Remove all build directories
- `/clean gcc` - Remove only GCC build directory
- `/clean clang-libstdc++` - Remove only Clang + libstdc++ build directory
- `/clean clang-libc++` - Remove only Clang + libc++ build directory

## Steps

- **If no arguments are provided, remove all build directories**
   ```bash
   rm -rf build/
   ```

- **If a preset is specified, remove specific build directory**
   ```bash
   rm -rf build/<preset-name>/
   ```

## Build Directories

- `build/gcc/` - GCC build artifacts
- `build/clang-libstdc++/` - Clang + libstdc++ build artifacts
- `build/clang-libc++/` - Clang + libc++ build artifacts

## Notes

After cleaning, you'll need to run `/build` again before testing or running the project.
