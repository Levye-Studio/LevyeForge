
cmake_minimum_required(VERSION 3.20)

if(POLICY CMP0170)
    cmake_policy(SET CMP0170 NEW)
endif()

project(
    LevyeForge
    VERSION 0.1.0
    LANGUAGES C CXX
)

if(APPLE)
    enable_language(OBJC)
endif()

# ---------------------------------------------------------
# Compiler configuration
# ---------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------
# LevyeKit configuration
# ---------------------------------------------------------

set(
    FORGE_LEVYEKIT_ROOT
    ""
    CACHE PATH "Optional local LevyeKit checkout"
)

set(
    FORGE_LEVYEKIT_COMMIT
    "46b382bb846b5e6729ff740fad3123988b175499"
)

set(LEVYE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(LEVYE_BUILD_TOOLS OFF CACHE BOOL "" FORCE)

set(LEVYE_WITH_IMGUI ON CACHE BOOL "" FORCE)
set(LEVYE_WITH_IMGUI_DOCKING ON CACHE BOOL "" FORCE)
set(LEVYE_WITH_IMGUI_DEMO ON CACHE BOOL "" FORCE)

set(LEVYE_WITH_SERIALIZATION ON CACHE BOOL "" FORCE)
set(LEVYE_WITH_ANIMATION OFF CACHE BOOL "" FORCE)
set(LEVYE_WITH_PHYSICS OFF CACHE BOOL "" FORCE)

# ---------------------------------------------------------
# LevyeKit dependency
# ---------------------------------------------------------

if(FORGE_LEVYEKIT_ROOT)

    if(NOT EXISTS "${FORGE_LEVYEKIT_ROOT}/CMakeLists.txt")
        message(FATAL_ERROR
            "Invalid LevyeKit path: ${FORGE_LEVYEKIT_ROOT}"
        )
    endif()

    message(STATUS "Forge: Using local LevyeKit checkout")
    message(STATUS "Forge: ${FORGE_LEVYEKIT_ROOT}")

    add_subdirectory(
        "${FORGE_LEVYEKIT_ROOT}"
        "${CMAKE_BINARY_DIR}/LevyeKit"
    )

else()

    include(FetchContent)

    message(STATUS "Forge: Fetching pinned LevyeKit dependency")

    FetchContent_Declare(
        levyekit
        GIT_REPOSITORY https://github.com/Levye-Studio/LevyeKit.git
        GIT_TAG ${FORGE_LEVYEKIT_COMMIT}
    )

    FetchContent_MakeAvailable(levyekit)

endif()

# ---------------------------------------------------------
# Editor dependencies — Native File Dialog Extended
# ---------------------------------------------------------

include(FetchContent)

set(
    FORGE_NFD_COMMIT
    "65b2f070a0fcfee0d453a64e770a217ab0b6ff4f"
)

set(NFD_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(NFD_BUILD_SDL2_TESTS OFF CACHE BOOL "" FORCE)
set(NFD_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    nativefiledialog
    GIT_REPOSITORY
        https://github.com/btzy/nativefiledialog-extended.git
    GIT_TAG
        ${FORGE_NFD_COMMIT}
)

FetchContent_MakeAvailable(nativefiledialog)

set_target_properties(
    nfd
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
)

# ---------------------------------------------------------
# Dependency validation
# ---------------------------------------------------------

foreach(required_target
    LevyeKit
    raylib
    LevyeDearImGui
    nfd
)

    if(NOT TARGET ${required_target})
        message(FATAL_ERROR
            "Forge: Missing required target ${required_target}"
        )
    endif()

endforeach()

# ---------------------------------------------------------
# Output configuration
# ---------------------------------------------------------

get_filename_component(
    FORGE_BUILD_NAME
    "${CMAKE_BINARY_DIR}"
    NAME
)

set(
    FORGE_OUTPUT_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/Targets/${FORGE_BUILD_NAME}"
)

# ---------------------------------------------------------
# Native File Dialog output configuration
# ---------------------------------------------------------

set_target_properties(
    nfd
    PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/lib"

        ARCHIVE_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/lib"

        RUNTIME_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/bin"
)

# ---------------------------------------------------------
# Configuration summary
# ---------------------------------------------------------

message(STATUS "")
message(STATUS "========== Levye Forge ==========")
message(STATUS "Version:       ${PROJECT_VERSION}")
message(STATUS "Configuration: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler:      ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Architecture:  ${CMAKE_SYSTEM_PROCESSOR}")
message(STATUS "LevyeKit pin:  ${FORGE_LEVYEKIT_COMMIT}")
message(STATUS "ImGui:         ${LEVYE_WITH_IMGUI}")
message(STATUS "ImGui docking: ${LEVYE_WITH_IMGUI_DOCKING}")
message(STATUS "ImGui demo:    ${LEVYE_WITH_IMGUI_DEMO}")
message(STATUS "Serialization: ${LEVYE_WITH_SERIALIZATION}")
message(STATUS "Animation:     ${LEVYE_WITH_ANIMATION}")
message(STATUS "Physics:       ${LEVYE_WITH_PHYSICS}")
message(STATUS "Output:        ${FORGE_OUTPUT_DIR}")
message(STATUS "File dialogs:  NFD Extended")
message(STATUS "NFD revision:  ${FORGE_NFD_COMMIT}")
message(STATUS "=================================")
message(STATUS "")

# ---------------------------------------------------------
# Forge editor host
# ---------------------------------------------------------

add_executable(
    ForgeEditor
    Editor/Source/Main.cpp
)

target_link_libraries(
    ForgeEditor
    PRIVATE
        LevyeKit
        LevyeDearImGui
)

set_target_properties(
    ForgeEditor
    PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/bin"
)


# ---------------------------------------------------------
# Forge editor module
# ---------------------------------------------------------

add_library(
    ForgeEditorModule
    SHARED
        Editor/Source/EditorModule.cpp
        Editor/Source/EditorApplication.cpp

        Editor/Source/UI/EditorTheme.cpp
        Editor/Source/UI/MenuBar.cpp
        Editor/Source/UI/Toolbar.cpp
        Editor/Source/UI/StatusBar.cpp
        Editor/Source/UI/EditorWorkspace.cpp

        Editor/Source/Panels/DiagnosticsPanel.cpp
        Editor/Source/Panels/PreferencesPanel.cpp
        Editor/Source/Panels/SceneViewPanel.cpp
        Editor/Source/Panels/OpenProjectDialog.cpp

        Editor/Source/Settings/EditorSettings.cpp

        Editor/Source/Project/ProjectManager.cpp
        Editor/Source/Project/ProjectPaths.cpp

        Editor/Source/Viewport/SceneViewport.cpp
        Editor/Source/Viewport/EditorCamera.cpp
        Editor/Source/Viewport/EditorGrid.cpp
        Editor/Source/Viewport/PreviewScene.cpp
        Editor/Source/Viewport/ViewportToolbar.cpp
        Editor/Source/Viewport/ViewportOverlay.cpp
        Editor/Source/Viewport/OrientationGizmo.cpp
        Editor/Source/Viewport/ViewportStatusBar.cpp

        Editor/Source/Platform/FileDialog.cpp
)

target_include_directories(
    ForgeEditorModule
    PRIVATE
        "$<TARGET_PROPERTY:LevyeKit,INTERFACE_INCLUDE_DIRECTORIES>"
        "${CMAKE_CURRENT_SOURCE_DIR}/Editor/Source"
)

target_link_libraries(
    ForgeEditorModule
    PRIVATE
        raylib
        LevyeDearImGui
        nfd
)

target_compile_definitions(
    ForgeEditorModule
    PRIVATE
        LEVYE_WITH_IMGUI=1
        LEVYE_WITH_SERIALIZATION=1
)

set_target_properties(
    ForgeEditorModule
    PROPERTIES
        PREFIX ""
        LIBRARY_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/lib"
        RUNTIME_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/lib"
        ARCHIVE_OUTPUT_DIRECTORY
            "${FORGE_OUTPUT_DIR}/lib"
)

add_dependencies(
    ForgeEditor
    ForgeEditorModule
)

# ---------------------------------------------------------
# Forge tests
# ---------------------------------------------------------

option(
    FORGE_BUILD_TESTS
    "Build Levye Forge tests"
    ON
)

if(FORGE_BUILD_TESTS)

    enable_testing()

    add_executable(
        ForgeProjectContextTests
        Tests/Project/ProjectContextTests.cpp
    )

    target_include_directories(
        ForgeProjectContextTests
        PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/Editor/Source"
    )

    add_test(
        NAME Forge.ProjectContext
        COMMAND ForgeProjectContextTests
    )

    add_executable(
        ForgeProjectPathsTests
        Tests/Project/ProjectPathsTests.cpp
        Editor/Source/Project/ProjectPaths.cpp
    )

    target_include_directories(
        ForgeProjectPathsTests
        PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/Editor/Source"
    )

    add_test(
        NAME Forge.ProjectPaths
        COMMAND ForgeProjectPathsTests
    )

    add_executable(
        ForgeFileDialogSmokeTest
        Tests/Platform/FileDialogSmokeTest.cpp
        Editor/Source/Platform/FileDialog.cpp
    )

    target_include_directories(
        ForgeFileDialogSmokeTest
        PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/Editor/Source"
    )

    target_link_libraries(
        ForgeFileDialogSmokeTest
        PRIVATE
            nfd
    )

endif()