
#!/usr/bin/env bash

set -euo pipefail

# ---------------------------------------------------------
# Paths
# ---------------------------------------------------------

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

LOCAL_LEVYEKIT="${FORGE_LEVYEKIT_ROOT:-$HOME/Projects/LevyeKit}"

# ---------------------------------------------------------
# Defaults
# ---------------------------------------------------------

CONFIG="Debug"
BUILD=true
LAUNCH=true
CLEAN=false
DEPENDENCY="auto"

# ---------------------------------------------------------
# Help
# ---------------------------------------------------------

show_help() {
    cat <<EOF
Levye Forge — Development Runner

Usage:
  ./run.sh [options]

Options:
  --debug       Use Debug configuration (default)
  --release     Use Release configuration
  --no-build    Launch without building
  --build-only  Build without launching
  --clean       Clean and rebuild selected configuration
  --local       Use local LevyeKit checkout
  --remote      Use pinned remote LevyeKit dependency
  -h, --help    Display this help

Environment:
  FORGE_LEVYEKIT_ROOT
      Override the local LevyeKit checkout path.

Examples:
  ./run.sh
  ./run.sh --release
  ./run.sh --local --build-only
  ./run.sh --remote --clean
  ./run.sh --no-build
EOF
}

# ---------------------------------------------------------
# Arguments
# ---------------------------------------------------------

while [[ $# -gt 0 ]]; do
    case "$1" in
        --debug)
            CONFIG="Debug"
            ;;
        --release)
            CONFIG="Release"
            ;;
        --no-build)
            BUILD=false
            ;;
        --build-only)
            LAUNCH=false
            ;;
        --clean)
            CLEAN=true
            ;;
        --local)
            DEPENDENCY="local"
            ;;
        --remote)
            DEPENDENCY="remote"
            ;;
        -h|--help)
            show_help
            exit 0
            ;;
        *)
            echo "[Forge] Unknown option: $1" >&2
            exit 1
            ;;
    esac

    shift
done

if [[ "$BUILD" == false && "$CLEAN" == true ]]; then
    echo "[Forge] --clean cannot be combined with --no-build." >&2
    exit 1
fi

if [[ "$BUILD" == false && "$LAUNCH" == false ]]; then
    echo "[Forge] Nothing to do." >&2
    exit 1
fi

# ---------------------------------------------------------
# Build paths
# ---------------------------------------------------------

BUILD_DIR="$ROOT_DIR/Build/$CONFIG"
TARGET_DIR="$ROOT_DIR/Targets/$CONFIG"

EXECUTABLE="$TARGET_DIR/bin/ForgeEditor"

# ---------------------------------------------------------
# Dependency selection
# ---------------------------------------------------------

if [[ "$DEPENDENCY" == "auto" ]]; then
    if [[ -f "$LOCAL_LEVYEKIT/CMakeLists.txt" ]]; then
        DEPENDENCY="local"
    else
        DEPENDENCY="remote"
    fi
fi

CMAKE_ARGS=(
    -S "$ROOT_DIR"
    -B "$BUILD_DIR"
    "-DCMAKE_BUILD_TYPE=$CONFIG"
)

if [[ "$DEPENDENCY" == "local" ]]; then
    if [[ ! -f "$LOCAL_LEVYEKIT/CMakeLists.txt" ]]; then
        echo "[Forge] Local LevyeKit checkout not found:" >&2
        echo "        $LOCAL_LEVYEKIT" >&2
        exit 1
    fi

    CMAKE_ARGS+=(
        "-DFORGE_LEVYEKIT_ROOT=$LOCAL_LEVYEKIT"
    )
else
    CMAKE_ARGS+=(
        "-DFORGE_LEVYEKIT_ROOT="
    )
fi

# ---------------------------------------------------------
# Summary
# ---------------------------------------------------------

echo
echo "======================================"
echo " Levye Forge — Development Runner"
echo "======================================"
echo " Configuration : $CONFIG"
echo " Dependency    : $DEPENDENCY"
echo " Build         : $BUILD"
echo " Launch        : $LAUNCH"
echo "======================================"
echo

# ---------------------------------------------------------
# Clean
# ---------------------------------------------------------

if [[ "$CLEAN" == true ]]; then
    echo "[Forge] Cleaning $CONFIG..."

    rm -rf -- "$BUILD_DIR"
    rm -rf -- "$TARGET_DIR"
fi

# ---------------------------------------------------------
# Configure and build
# ---------------------------------------------------------

if [[ "$BUILD" == true ]]; then
    echo "[Forge] Configuring..."

    cmake "${CMAKE_ARGS[@]}"

    echo "[Forge] Building..."

    cmake --build "$BUILD_DIR" \
        --config "$CONFIG" \
        --target ForgeEditor \
        --parallel

    echo "[Forge] Build complete."
fi

# ---------------------------------------------------------
# Launch
# ---------------------------------------------------------

if [[ "$LAUNCH" == true ]]; then
    if [[ ! -x "$EXECUTABLE" ]]; then
        echo "[Forge] Executable not found:" >&2
        echo "        $EXECUTABLE" >&2
        exit 1
    fi

    echo "[Forge] Launching Levye Forge..."

    cd "$ROOT_DIR"

    exec "$EXECUTABLE"
fi
