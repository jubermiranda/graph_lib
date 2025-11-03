#!/usr/bin/env bash
# Helper CLI to manage CMake presets for this project.
# Usage: scripts/tools.sh [-t debug|test|release] <clean|build|remake> [cmake args...]

set -euo pipefail

usage() {
  cat <<'USAGE'
Usage: scripts/tools.sh [-t TYPE] ACTION [cmake args]
  ACTION: clean | build | remake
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
  *)
    usage
    ;;
 esac
