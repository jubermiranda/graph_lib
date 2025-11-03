# Repository Guidelines

## Project Structure & Module Organization
The `graph_lib` target defined in the root `CMakeLists.txt` drives the build. Public headers live under `include/`, mirroring implementations in `src/` so every component pairs a lightweight `.h` with a focused `.cxx`. Shared helpers belong in the corresponding `utils/` subfolders, while GoogleTest suites and fixtures reside in `tests/`. Auxiliary tooling now lives in `scripts/`, which hosts the CMake orchestration script used throughout these instructions.

## Build, Test, and Development Commands
Manage build directories through `scripts/tools.sh`. Run `scripts/tools.sh clean` for a fresh Debug configure with tests enabled; append `-t test` for an optimized build that still generates tests, or `-t release` when packaging without the test target. Use `scripts/tools.sh build` to compile the current profile, and `scripts/tools.sh remake` to reconfigure and rebuild in one step. All modes keep `compile_commands.json` in sync for IDEs and static analysis.

## Coding Style & Naming Conventions
We compile as C++17—favor modern language features, RAII, and explicit ownership. Retain the `.h`/`.cxx` pairing convention with four-space indentation. Prefer `snake_case` for free functions and files, `CamelCase` for classes, structs, and test fixtures (e.g., `SampleTestFixture`). Keep headers minimal, include only what you use, and run `clang-format` (LLVM style) before publishing changes when available.

## Testing Guidelines
GoogleTest powers the suite. Add new coverage with `TEST` or `TEST_F` blocks in files named `test_<feature>.cxx` under `tests/`. After building, execute `./.build/tests/test_graph` directly; its exit status gates CI expectations. Avoid the release profile when authoring tests because `-t release` disables the test target. Expand cases around graph connectivity, matrix conversions, and loader edge cases.

## Commit & Pull Request Guidelines
Use concise, present-tense commit subjects such as "Add adjacency matrix builder," mirroring the existing history. Reference issues or tasks in commit bodies only when necessary, and keep each commit focused. Pull requests should explain the problem, outline behavioral or API changes, list added tests, and mention follow-up work. Provide build and test evidence—especially when touching core graph components or loader utilities.
