---
description: Run tests for the web-browser-engineering project
auto_execution_mode: 2
---

# Test Project

This workflow runs the test suite for the web-browser-engineering C++ project using CMake test presets.

## Usage

Run `/test` to use the default GCC configuration, or specify a compiler:
- `/test gcc` - Test with GCC (default)
- `/test clang-libstdc++` - Test with Clang and libstdc++
- `/test clang-libc++` - Test with Clang and libc++

## Steps

1. **Ensure project is built**
   `/build <preset-name>`

2. **After the build ends successfully, run the test suite**
   ```bash
   ctest --preset=<preset-name>
   ```

## Available Test Presets

- `gcc` - Tests GCC build with output on failure
- `clang-libstdc++` - Tests Clang + libstdc++ build with output on failure
- `clang-libc++` - Tests Clang + libc++ build with output on failure

## Requirements

- Project must be built first (workflow handles this automatically)
- CMake 4.1 or later
- C++26 compatible compiler
- Boost.μt framework

## Output

Test results are displayed in the terminal with detailed output on failures. Test executables are located in the respective build directories.
