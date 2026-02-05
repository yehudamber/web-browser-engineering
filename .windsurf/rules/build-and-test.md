---
trigger: always_on
---
# Coding Agent Rules

## Build and Test Verification

**RULE**: Coding agents must always use the existing `/build` or `/test` workflows when checking changes in the web-browser-engineering project.

### Requirements

- **NEVER** use direct cmake commands or alternative build methods
- **ALWAYS** use `/build` for compilation verification
- **ALWAYS** use `/test` for functionality verification
- Both workflows are located in `.windsurf/workflows/`
- Supported configurations: `gcc`, `clang-libstdc++`, `clang-libc++`

### Usage Examples

```bash
# Build with GCC (default)
/build

# Build with specific compiler
/build clang-libstdc++

# Test with GCC (default)
/test

# Test with specific compiler
/test clang-libc++
```

### Rationale

This rule ensures:
- Consistent build environment across all agents
- Proper use of project's CMake presets
- Comprehensive verification through both compilation and testing
- Reproducible results across different machines

### Enforcement

This rule applies to all coding agents working on this project, regardless of the machine or environment they are operating in.
