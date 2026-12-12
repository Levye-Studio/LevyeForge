
#!/usr/bin/env bash

set -euo pipefail

# ---------------------------------------------------------
# Paths
# ---------------------------------------------------------

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

LOCAL_LEVYEKIT="${FORGE_LEVYEKIT_ROOT:-$HOME/Projects/LevyeKit-Integration}"

# ---------------------------------------------------------
# Defaults
# ---------------------------------------------------------

CONFIG="Debug"
BUILD=true
LAUNCH=true
CLEAN=false
OFFLINE=false
DEPENDENCY="auto"

# ---------------------------------------------------------
# Utilities
# ---------------------------------------------------------

fail() {
    echo "[Forge] $*" >&2
    exit 1
}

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
  --offline     Build using previously cached dependencies
  --local       Use local LevyeKit integration checkout
  --remote      Use pinned remote LevyeKit dependency
  -h, --help    Display this help

Environment:
  FORGE_LEVYEKIT_ROOT
      Override the local LevyeKit checkout path.

Default local dependency:
  ~/Projects/LevyeKit-Integration

Build directories:
  Build/EditorDebug
  Build/EditorRelease

Offline mode:
  Requires a previously configured build directory.
  Cannot be combined with --clean or --no-build.
  Disables FetchContent downloads and updates.

Examples:
  ./run.sh --offline
  ./run.sh --offline --build-only
  ./run.sh --release --offline --build-only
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
        --offline)
            OFFLINE=true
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
            fail "Unknown option: $1"
            ;;
    esac

    shift
done

if [[ "$BUILD" == false && "$CLEAN" == true ]]; then
    fail "--clean cannot be combined with --no-build."
fi

if [[ "$BUILD" == false && "$LAUNCH" == false ]]; then
    fail "Nothing to do."
fi

if [[ "$OFFLINE" == true && "$CLEAN" == true ]]; then
    fail "--offline cannot be combined with --clean."
fi

if [[ "$OFFLINE" == true && "$BUILD" == false ]]; then
    fail "--offline requires a build. Use --no-build to launch an existing editor."
fi

# ---------------------------------------------------------
# Build paths
# ---------------------------------------------------------

BUILD_NAME="Editor${CONFIG}"

BUILD_DIR="$ROOT_DIR/Build/$BUILD_NAME"
TARGET_DIR="$ROOT_DIR/Targets/$BUILD_NAME"

EXECUTABLE="$TARGET_DIR/bin/ForgeEditor"
CACHE_FILE="$BUILD_DIR/CMakeCache.txt"

# ---------------------------------------------------------
# Launch-only workflow
# ---------------------------------------------------------

if [[ "$BUILD" == false ]]; then
    if [[ "$DEPENDENCY" != "auto" ]]; then
        fail "--local and --remote require a build."
    fi

    if [[ ! -x "$EXECUTABLE" ]]; then
        fail "Executable not found: $EXECUTABLE"
    fi

    echo "[Forge] Launching existing $BUILD_NAME build..."

    cd "$ROOT_DIR"
    exec "$EXECUTABLE"
fi

# ---------------------------------------------------------
# Dependency selection
# ---------------------------------------------------------

if [[ "$DEPENDENCY" == "auto" ]]; then
    if [[ -f "$LOCAL_LEVYEKIT/CMakeLists.txt" ]]; then
        DEPENDENCY="local"
    elif [[ -n "${FORGE_LEVYEKIT_ROOT:-}" ]]; then
        fail "Invalid FORGE_LEVYEKIT_ROOT: $LOCAL_LEVYEKIT"
    else
        DEPENDENCY="remote"
    fi
fi

DEPENDENCY_ROOT=""
DEPENDENCY_COMMIT=""

if [[ "$DEPENDENCY" == "local" ]]; then
    if [[ ! -f "$LOCAL_LEVYEKIT/CMakeLists.txt" ]]; then
        fail "Local LevyeKit checkout not found: $LOCAL_LEVYEKIT"
    fi

    DEPENDENCY_ROOT="$(cd "$LOCAL_LEVYEKIT" && pwd -P)"

    if ! DEPENDENCY_COMMIT="$(
        git -C "$DEPENDENCY_ROOT" rev-parse HEAD 2>/dev/null
    )"; then
        DEPENDENCY_COMMIT="unknown"
    fi
fi

# ---------------------------------------------------------
# Existing cache validation
# ---------------------------------------------------------

if [[ -f "$CACHE_FILE" && "$CLEAN" == false ]]; then

    CACHED_ROOT="$(
        sed -n 's/^FORGE_LEVYEKIT_ROOT:PATH=//p' "$CACHE_FILE"
    )"

    CACHED_CONFIG="$(
        sed -n 's/^CMAKE_BUILD_TYPE:STRING=//p' "$CACHE_FILE"
    )"

    if [[ "$CACHED_ROOT" != "$DEPENDENCY_ROOT" ]]; then
        echo "[Forge] Dependency configuration changed." >&2
        echo "        Previous: ${CACHED_ROOT:-remote}" >&2
        echo "        Selected: ${DEPENDENCY_ROOT:-remote}" >&2

        fail "Run again with --clean to switch dependencies."
    fi

    if [[ "$CACHED_CONFIG" != "$CONFIG" ]]; then
        fail "Build configuration changed. Run again with --clean."
    fi
fi

# ---------------------------------------------------------
# Offline validation
# ---------------------------------------------------------

if [[ "$OFFLINE" == true ]]; then
    [[ -f "$CACHE_FILE" ]] ||
        fail "Offline build unavailable. Run an online build first."

    REQUIRED_DEPENDENCIES=(
        imgui:imgui.cpp
        rlimgui:rlImGui.cpp
        tomlplusplus:CMakeLists.txt
        yaml_cpp:CMakeLists.txt
        nativefiledialog:CMakeLists.txt
    )

    if [[ "$DEPENDENCY" == "remote" ]]; then
        REQUIRED_DEPENDENCIES+=(levyekit:CMakeLists.txt)
    fi

    for entry in "${REQUIRED_DEPENDENCIES[@]}"; do
        dependency="${entry%%:*}"
        required_file="${entry#*:}"
        SOURCE_DIR="$BUILD_DIR/_deps/${dependency}-src"
        [[ -f "$SOURCE_DIR/$required_file" ]] ||
            fail "Offline dependency missing: $dependency. Run an online build first."
    done

    echo "[Forge] Offline dependency preflight passed."
fi

# ---------------------------------------------------------
# CMake configuration
# ---------------------------------------------------------

CMAKE_ARGS=(
    -S "$ROOT_DIR"
    -B "$BUILD_DIR"
    "-DCMAKE_BUILD_TYPE=$CONFIG"
    "-DFORGE_LEVYEKIT_ROOT=$DEPENDENCY_ROOT"
)

if [[ "$OFFLINE" == true ]]; then
    CMAKE_ARGS+=(
        "-DFETCHCONTENT_FULLY_DISCONNECTED=ON"
        "-DFETCHCONTENT_UPDATES_DISCONNECTED=ON"
    )
else
    CMAKE_ARGS+=(
        "-DFETCHCONTENT_FULLY_DISCONNECTED=OFF"
        "-DFETCHCONTENT_UPDATES_DISCONNECTED=OFF"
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
echo " Build name    : $BUILD_NAME"
echo " Dependency    : $DEPENDENCY"

if [[ "$DEPENDENCY" == "local" ]]; then
    echo " LevyeKit root : $DEPENDENCY_ROOT"
    echo " LevyeKit HEAD : $DEPENDENCY_COMMIT"
else
    echo " LevyeKit      : CMake pinned revision"
fi

echo " Build         : $BUILD"
echo " Launch        : $LAUNCH"
echo " Clean         : $CLEAN"
echo " Offline       : $OFFLINE"
echo "======================================"
echo

# ---------------------------------------------------------
# Clean
# ---------------------------------------------------------

if [[ "$CLEAN" == true ]]; then
    echo "[Forge] Cleaning $BUILD_NAME..."

    rm -rf -- "$BUILD_DIR"
    rm -rf -- "$TARGET_DIR"
fi

# ---------------------------------------------------------
# Configure and build
# ---------------------------------------------------------

echo "[Forge] Configuring..."

cmake "${CMAKE_ARGS[@]}"

echo "[Forge] Building..."

cmake --build "$BUILD_DIR" \
    --config "$CONFIG" \
    --target ForgeEditor \
    --parallel

echo "[Forge] Build complete."

# ---------------------------------------------------------
# Launch
# ---------------------------------------------------------

if [[ "$LAUNCH" == true ]]; then
    if [[ ! -x "$EXECUTABLE" ]]; then
        fail "Executable not found: $EXECUTABLE"
    fi

    echo "[Forge] Launching Levye Forge..."

    cd "$ROOT_DIR"

    exec "$EXECUTABLE"
fi
