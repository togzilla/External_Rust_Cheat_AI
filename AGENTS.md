# AGENTS.md

## Project Overview

NullkD is a Windows-only C++ project consisting of three components:

| Component | Directory | Build System |
|---|---|---|
| Kernel Driver (`.sys`) | `NullKD/` | Visual Studio / WDK (`NullkD.sln`) |
| User Mode Overlay (`.exe`) | `User/` | Visual Studio (`User.sln`) |
| kdmapper (`.exe`) | `kdmapper/` | Visual Studio (`kdmapper.vcxproj`) |

All dependencies (ImGui, MinHook) are vendored in `User/imgui/` and `User/minhook/`. There are no package managers, no test frameworks, and no CI/CD pipelines.

## Cursor Cloud specific instructions

### Environment constraints

This project targets **Windows only** (MSVC, Windows SDK, WDK, DirectX 11, kernel APIs). It **cannot be fully built or run on the Linux-based Cloud Agent VM**. The `.sln` and `.vcxproj` files require Visual Studio on Windows.

### What CAN be done on Linux

1. **Build the vendored ImGui null example** (cross-platform headless build):
   ```
   make -C User/imgui/examples/example_null
   ```
   This validates the vendored ImGui library compiles correctly with g++.

2. **Run the ImGui null example**:
   ```
   User/imgui/examples/example_null/example_null
   ```
   Expect 20 `NewFrame()` lines followed by `DestroyContext()`.

3. **Static analysis with cppcheck** (lint substitute):
   ```
   cppcheck --enable=all --suppress=missingIncludeSystem --suppress=missingInclude --suppress=unusedFunction --language=c++ --std=c++17 --force <source_files>
   ```
   Run against files in `User/main.cpp`, `User/*.h`, `NullKD/*.cpp`, `NullKD/*.h`, `kdmapper/*.cpp`.

### What CANNOT be done on Linux

- Full project build (requires MSVC v143 toolset, Windows SDK, WDK)
- Running the compiled executables (Win32/kernel binaries)
- End-to-end testing (requires Windows + the Rust game running)

### Build order (on Windows)

Per `README.md` Quick Start: build Driver solution first, then User Mode. Use `kdmapper` to load the driver.
