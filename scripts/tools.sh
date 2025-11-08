#!/usr/bin/env bash
# Helper CLI to manage CMake presets for this project.
# Usage: scripts/tools.sh [-t debug|test|release] <clean|build|remake|run|brun|full> [args...]

set -euo pipefail

usage() {
  cat <<'USAGE'
Usage: scripts/tools.sh [-t TYPE] ACTION [args]
  ACTION:
    clean  - wipe build directory then configure
    build  - configure if needed and build (extra args -> cmake --build)
    remake - clean + build
    run    - execute .build/tests/test_graph (extra args -> test binary)
    brun   - build, then run (extra args -> test binary)
    full   - clean, build (fresh), then run (extra args -> test binary)
  -t TYPE: debug (default) | test | release
USAGE
  exit 1
}

TYPE="debug"

while getopts ":t:h" opt; do
  case "$opt" in
    t)
      TYPE="$OPTARG"
      ;;
    h)
      usage
      ;;
    :)  # Missing argument
      echo "Option -$OPTARG requires an argument." >&2
      usage
      ;;
    \?)
      echo "Unknown option: -$OPTARG" >&2
      usage
      ;;
  esac
done
shift $((OPTIND - 1))

ACTION=${1:-}
if [[ -z "$ACTION" ]]; then
  usage
fi
shift || true

configure() {
  local build_type build_tests
  case "$TYPE" in
    debug)
      build_type="Debug"
      build_tests="ON"
      ;;
    test)
      build_type="Release"
      build_tests="ON"
      ;;
    release)
      build_type="Release"
      build_tests="OFF"
      ;;
    *)
      echo "Unknown build type '$TYPE'. Use debug, test, or release." >&2
      exit 1
      ;;
  esac

  cmake -S . -B .build \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DCMAKE_BUILD_TYPE="$build_type" \
    -DBUILD_TESTS="$build_tests"

  ln -sf .build/compile_commands.json compile_commands.json
}

clean() {
  rm -rf .build
  configure
}

build() {
  if [[ ! -d .build ]]; then
    configure
  fi
  cmake --build .build "$@"
}

run_tests() {
  if [[ ! -d .build ]]; then
    echo "Build directory '.build' not found. Run build first." >&2
    exit 1
  fi

  local test_binary=".build/tests/test_graph"
  if [[ ! -x "$test_binary" ]]; then
    echo "Test binary '$test_binary' not found. Run build first." >&2
    exit 1
  fi

  "$test_binary" "$@"
}

case "$ACTION" in
  clean)
    clean
    ;;
  build)
    build "$@"
    ;;
  remake)
    clean
    build "$@"
    ;;
  run)
    run_tests "$@"
    ;;
  brun)
    build
    "$0" -t "$TYPE" run "$@"
    ;;
  full)
    clean
    build
    run_tests "$@"
    ;;
  *)
    usage
    ;;
 esac
