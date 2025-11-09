# graph_lib

Note: This README currently documents Linux usage. Windows instructions will be added soon.
Tip: If you're on Windows and have WSL installed, you can run these Linux steps directly in a WSL shell.

A small, didactic C++17 graph library used in an academic context (Graph Theory). It includes directed/undirected graph models, a plain‑text graph loader, and matrix representations (adjacency and incidence) with consistent stream output for inspection and testing. A simple CLI is provided to load a graph file and print the graph plus its matrices.

## Quickstart (Linux)

Clone, build, and run with a sample file:

```
git clone https://github.com/jubermiranda/graph_lib
cd graph_lib
./scripts/tools.sh build
./.build/graph tests/data/valid_input_graph_directed.txt
```

Sample graph files live under `tests/data/`, but you can pass any file path you create yourself as long as it follows the documented format.

## Features
- Directed (`GraphDir`) and undirected (`GraphNoDir`) graphs
- Text file loader with readable syntax (`GraphLoader`)
- Adjacency and incidence matrices with `operator<<`
- Graph `operator<<` with header (type, size, simplicity flags, degree sequence) and body (vertex list and adjacency lists)
- GoogleTest suite exercising loader and matrix formatting

## Project Layout
- `include/`, `src/` — paired headers/implementations per component
- `include/components/`, `src/components/` — vertex/edge types and matrices
- `include/utils/`, `src/utils/` — file loader and helpers
- `tests/` — GoogleTest sources; data files under `tests/data/`
- `scripts/tools.sh` — build/test orchestration script
- `doc/` — supplemental documentation

## Dependencies
- C++17 compiler (GCC/Clang/MSVC)
- CMake ≥ 3.14
- GoogleTest (only when building tests)
  - Tests use `find_package(GTest REQUIRED)`, so GTest must be available on your system when `BUILD_TESTS=ON` (default via the script profiles below).
- Bash (to use `scripts/tools.sh`)

## Build and Run (via script)
The `scripts/tools.sh` script manages build directories and profiles and keeps `compile_commands.json` in sync.

- Configure + build (Debug with tests):
  - `scripts/tools.sh build`
- Clean then configure (fresh Debug with tests):
  - `scripts/tools.sh clean`
- Reconfigure + rebuild in one shot:
  - `scripts/tools.sh remake`
- Build profiles:
  - Debug with tests (default): `scripts/tools.sh -t debug build`
  - Optimized with tests: `scripts/tools.sh -t test build`
  - Release without tests: `scripts/tools.sh -t release build`

### Running the CLI
After building, the executable lives under `.build/`.
- `./.build/graph <graph_file>`
- Example: `./.build/graph tests/data/valid_input_graph_directed.txt`

The CLI prints:
- Graph header (type, totals, simple/loop/parallel flags, degree sequence)
- Vertex list and adjacency lists
- Adjacency matrix
- Incidence matrix

### Running Tests
- Build (any profile with tests enabled): `scripts/tools.sh -t debug build`
- Run tests:
  - `scripts/tools.sh run` (or `brun` to build then run)
  - Or execute binary directly: `./.build/tests/test_graph`

## Graph File Format (short)
- First line: `<V> <E> <is_directed>` (e.g., `3 3 1`)
- Second line: vertex names separated by spaces
- Following lines: edges using connectors:
  - Undirected: `-` (e.g., `a - b`)
  - Directed: `->`, `<-`, `<->` (e.g., `a -> b`, `a <-> b`)

See `doc/graph_file_in_syntaxe.md` and samples under `tests/data/` for examples, including heavier inputs.

## Notes
- The library’s stream outputs are deterministic and test‑friendly, enabling straightforward snapshot‑style assertions.
- When building in `-t release`, the test target is disabled (no GoogleTest dependency required).
