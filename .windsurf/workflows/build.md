---
description: Build the web-browser-engineering project with different compiler configurations
auto_execution_mode: 2
---

# Build Project

This workflow builds the web-browser-engineering C++ project using CMake presets.

## Usage
Run `/build` to use the default GCC configuration, or specify a compiler:
- `/build gcc` - Build with GCC (default)
- `/build clang-libstdc++` - Build with Clang and libstdc++
- `/build clang-libc++` - Build with Clang and libc++

## Steps

1. **Configure the project** (if not already configured)
   ```bash
   cmake --preset=<preset-name>
   ```

2. **After the configuration ends successfully, build the project**
   ```bash
   cmake --build --preset=<preset-name>
   ```

## Available Presets

### Configure Presets
- `gcc` - GCC Debug build
- `clang-libstdc++` - Clang + libstdc++ Debug build
- `clang-libc++` - Clang + libc++ Debug build

### Build Presets
- `gcc` - Uses gcc configure preset
- `clang-libstdc++` - Uses clang-libstdc++ configure preset
- `clang-libc++` - Uses clang-libc++ configure preset

## Requirements

- CMake 4.1 or later
- C++26 compatible compiler (GCC or Clang)
- Ninja build system
- Boost.μt framework (included as git submodule)

## Output

Built executables will be placed in:
- `build/gcc/` for GCC builds
- `build/clang-libstdc++/` for Clang + libstdc++ builds
- `build/clang-libc++/` for Clang + libc++ builds
