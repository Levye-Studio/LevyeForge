<a id="readme-top"></a>

<!-- PROJECT SHIELDS -->
[![Contributors][contributors-shield]][contributors-url]
[![Forks][forks-shield]][forks-url]
[![Stargazers][stars-shield]][stars-url]
[![Issues][issues-shield]][issues-url]
[![Apache License][license-shield]][license-url]

<!-- PROJECT LOGO -->
<br />
<div align="center">
  <a href="https://github.com/Levye-Studio/LevyeForge">
    <img src="images/logo.png" alt="Levye Forge logo" width="80" height="80">
  </a>

  <h3 align="center">Levye Forge</h3>

  <p align="center">
    Levye Studio's editor-first 3D game engine, powered by LevyeKit.
    <br />
    <a href="#usage"><strong>Explore the docs »</strong></a>
    <br />
    <br />
    <a href="#editor-preview">View Editor</a>
    &middot;
    <a href="https://github.com/Levye-Studio/LevyeForge/issues/new?labels=bug">Report Bug</a>
    &middot;
    <a href="https://github.com/Levye-Studio/LevyeForge/issues/new?labels=enhancement">Request Feature</a>
  </p>
</div>

<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li><a href="#about-the-project">About The Project</a>
      <ul>
        <li><a href="#editor-preview">Editor Preview</a></li>
        <li><a href="#built-with">Built With</a></li>
        <li><a href="#architecture">Architecture</a></li>
      </ul>
    </li>
    <li><a href="#getting-started">Getting Started</a>
      <ul>
        <li><a href="#prerequisites">Prerequisites</a></li>
        <li><a href="#installation">Installation</a></li>
      </ul>
    </li>
    <li><a href="#usage">Usage</a>
      <ul>
        <li><a href="#editor-workspace">Editor Workspace</a></li>
        <li><a href="#viewport-controls">Viewport Controls</a></li>
        <li><a href="#project-selection">Project Selection</a></li>
        <li><a href="#editor-preferences">Editor Preferences</a></li>
        <li><a href="#development-workflow">Development Workflow</a></li>
      </ul>
    </li>
    <li><a href="#roadmap">Roadmap</a></li>
    <li><a href="#legacy-engine">Legacy Engine</a></li>
    <li><a href="#contributing">Contributing</a></li>
    <li><a href="#license">License</a></li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#acknowledgments">Acknowledgments</a></li>
  </ol>
</details>

<!-- ABOUT THE PROJECT -->
## About The Project

Levye Forge is an open-source, editor-first 3D game engine developed by Levye Studio and powered by [LevyeKit](https://github.com/Levye-Studio/LevyeKit), a lightweight C++20 game framework built on raylib.

Forge aims to provide a visual game creation environment while keeping projects compatible with LevyeKit's standalone development and distribution workflows.

> LevyeKit provides the technology. Levye Forge provides the game creation environment.

**Development status:** v0.1.0-dev — Editor Foundation. The dockable editor workspace and viewport are functional, and native project selection is implemented. Scene authoring, project activation and game execution from the editor are not yet available.

### Editor Preview

[![Levye Forge editor screenshot][product-screenshot]](images/screenshot.png)

The current editor includes a customizable dockable workspace, persistent panel layouts, a 3D preview viewport, perspective camera, ground grid, orientation indicator, editor toolbar, diagnostics, persistent preferences and native file dialogs. The preview primitives are diagnostic geometry, not an editable game scene.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### Built With

- [![C++][C++-shield]][C++-url] (C++20)
- [CMake](https://cmake.org/)
- [LevyeKit](https://github.com/Levye-Studio/LevyeKit) v0.6.1-rc.1
- [raylib](https://github.com/raysan5/raylib) — through LevyeKit
- [Dear ImGui](https://github.com/ocornut/imgui) and [rlImGui](https://github.com/raylib-extras/rlImGui) — through LevyeKit
- [Native File Dialog Extended](https://github.com/btzy/nativefiledialog-extended) v1.4.1

### Architecture

```text
Levye Forge Editor
        |
Forge authoring and integration layer
        |
LevyeKit runtime and project tools
        |
raylib and managed dependencies
```

Forge owns the editor interface, authoring tools and project workflow. LevyeKit owns reusable runtime systems, platform integration and game development tools. The editor runs through LevyeKit's host lifecycle using a hot-reloadable `ForgeEditorModule`; it does not create a second windowing or rendering stack.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- GETTING STARTED -->
## Getting Started

### Prerequisites

- Git
- CMake 3.20 or newer (dependencies may require a newer version)
- A C++20-capable compiler and platform build tools
- Bash for the development launcher
- Internet access for the initial dependency fetch, unless dependencies are already cached

The Debug editor has been validated on macOS ARM64. Windows, Linux and Release configurations are not yet validated. Linux builds may require additional native development packages.

### Installation

```sh
git clone --branch levyekit https://github.com/Levye-Studio/LevyeForge.git
cd LevyeForge
./run.sh
```

The launcher uses a local LevyeKit checkout at `~/Projects/LevyeKit-Integration` when available, otherwise it fetches the pinned revision. To explicitly use the pinned remote dependency:

```sh
./run.sh --remote
```

To use a compatible local checkout at another location:

```sh
FORGE_LEVYEKIT_ROOT=/path/to/LevyeKit ./run.sh --local
```

The tested LevyeKit revision is `46b382bb846b5e6729ff740fad3123988b175499` (v0.6.1-rc.1).

> **Build status:** Clean local Debug builds have been validated on macOS ARM64 with the pinned docking-enabled Dear ImGui integration and no local dependency patches. LevyeKit is currently a pre-release dependency. Remote fetching, offline reproducibility, Release builds and Windows/Linux validation remain outstanding.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- USAGE -->
## Usage

### Repository layout

- `Editor/Source/` — editor application, UI, panels, viewport, project tools and platform dialogs.
- `Tests/` — automated project tests and interactive dialog smoke testing.
- `images/` — repository logo and screenshots.
- `Build/` — generated CMake build files.
- `Targets/` — generated executables and libraries.
- `Config/` — local editor preferences and ImGui layout.

### Editor Workspace

Scene View and Diagnostics can be docked, resized, grouped into tabs or undocked. Layouts persist across restarts. Choose **View → Reset Workspace Layout** to restore the default 74/26 split and reopen both panels without resetting the camera. Preferences, the toolbar and status bar do not participate in docking. **Help → ImGui Demo** opens the development widget reference.

### Viewport Controls

| Control | Action |
| --- | --- |
| Right mouse + drag | Free look |
| Right mouse + WASD | Fly camera |
| Right mouse + Q/E | Vertical movement |
| Shift while flying | Increase movement speed |
| Middle mouse + drag | Pan |
| Shift + left mouse + drag | Pan (trackpad alternative) |
| Alt/Option + left mouse + drag | Orbit |
| Mouse wheel | Dolly |
| Home | Reset camera |
| Escape | Cancel active navigation |

The viewport toolbar provides grid visibility and camera reset controls. Navigation is isolated from other editor panels and modal dialogs. Transform tools can be selected, but entity manipulation and simulation controls are not implemented yet.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

### Project Selection

Choose **File → Open Project...** and select an existing `levye.project` file. Forge resolves the project directory and displays the manifest path or an error. Browse Again allows another selection without modifying project files.

This workflow currently validates filesystem paths only. Manifest content inspection and actual project activation await reusable LevyeKit project tooling. Symbolic-link manifests are not supported at this stage.

### Editor Preferences

Use **Edit → Preferences** to configure grid visibility, diagnostics, camera movement speed and look sensitivity. Editor settings are saved in `Config/EditorSettings.yaml`, and ImGui layout is stored in `Config/imgui.ini`.

### Development Workflow

```sh
./run.sh                  # Build and launch Debug
./run.sh --build-only     # Build without launching
./run.sh --no-build       # Launch an existing build
```

Debug builds use `Build/EditorDebug` and `Targets/EditorDebug`; Release builds use `Build/EditorRelease` and `Targets/EditorRelease`. Use `--clean` to rebuild the selected configuration or switch between local and remote dependencies. `--release` selects Release, which is not yet validated. An explicit `FORGE_LEVYEKIT_ROOT` overrides the default local checkout. The runner checks cached dependency paths but does not enforce the local checkout revision.

Compatible editor module changes can be hot-reloaded while Forge is running. Changes to the host or persistent editor state layout require a full restart.

Run the automated project tests:

```sh
cmake --build Build/EditorDebug --target ForgeProjectContextTests ForgeProjectPathsTests
ctest --test-dir Build/EditorDebug --output-on-failure
```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ROADMAP -->
## Roadmap

### v0.1.0 — Editor Foundation

- [x] LevyeKit integration and desktop editor foundation
- [x] Editor menus, toolbar, status bar and diagnostics
- [x] 3D preview viewport and camera navigation
- [x] Persistent editor preferences and compatible module hot reload
- [x] Native file dialogs and project selection foundation
- [x] Dockable editor workspace, persistent layouts and workspace reset
- [x] Dear ImGui Demo integration
- [ ] Editor log console
- [ ] Project inspection, activation and recent projects
- [ ] Project creation and module management
- [ ] Build, run and export integration
- [ ] Remote and offline build reproducibility, Release and cross-platform validation

### Future Development

Forge's development follows the availability of reusable LevyeKit capabilities. Future work includes scene hierarchy, entity inspection, transform editing, undo/redo, scene persistence, play mode, physics and animation authoring, navigation tools, graphics and model importing. These are planned capabilities, not current editor features.

See the [open issues][issues-url] for proposed features and reported bugs.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Legacy Engine

The original OpenGL/GLFW-based Levye Forge remains preserved on the [`legacy/opengl-glfw`](https://github.com/Levye-Studio/LevyeForge/tree/legacy/opengl-glfw) branch. It includes the earlier scene hierarchy, physics, animation, scripting and Power the Beacon demo.

The `levyekit` branch represents the new architecture. Legacy features are not automatically available in the new editor.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTRIBUTING -->
## Contributing

Open an issue to discuss a bug or feature, or submit a pull request with a focused change. Include steps to reproduce bugs and describe how you verified a fix.

1. Fork the project.
2. Create a branch for your change.
3. Build the editor and verify the affected behavior.
4. Open a pull request against `levyekit`.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- LICENSE -->
## License

Distributed under the Apache License 2.0. See [LICENSE](LICENSE) for details. Third-party dependencies and assets retain their respective licenses.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- CONTACT -->
## Contact

[Levye Studio](https://github.com/Levye-Studio)

Project: [LevyeForge](https://github.com/Levye-Studio/LevyeForge)

For bugs and feature requests, use the [issue tracker][issues-url].

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- ACKNOWLEDGMENTS -->
## Acknowledgments

- [Urban Engine](https://github.com/Genesis-Grid-Lab/urban-engine), originally developed by Nesmy Point Du Jour and contributors
- The maintainers of LevyeKit, raylib, Dear ImGui, rlImGui and Native File Dialog Extended
- [Best-README-Template](https://github.com/othneildrew/Best-README-Template) for this README layout
- [Shields.io](https://shields.io/) for the badges

<p align="right">(<a href="#readme-top">back to top</a>)</p>

<!-- MARKDOWN LINKS & IMAGES -->
[contributors-shield]: https://img.shields.io/github/contributors/Levye-Studio/LevyeForge.svg?style=for-the-badge
[contributors-url]: https://github.com/Levye-Studio/LevyeForge/graphs/contributors
[forks-shield]: https://img.shields.io/github/forks/Levye-Studio/LevyeForge.svg?style=for-the-badge
[forks-url]: https://github.com/Levye-Studio/LevyeForge/forks
[stars-shield]: https://img.shields.io/github/stars/Levye-Studio/LevyeForge.svg?style=for-the-badge
[stars-url]: https://github.com/Levye-Studio/LevyeForge/stargazers
[issues-shield]: https://img.shields.io/github/issues/Levye-Studio/LevyeForge.svg?style=for-the-badge
[issues-url]: https://github.com/Levye-Studio/LevyeForge/issues
[license-shield]: https://img.shields.io/github/license/Levye-Studio/LevyeForge.svg?style=for-the-badge
[license-url]: https://github.com/Levye-Studio/LevyeForge/blob/levyekit/LICENSE
[product-screenshot]: images/screenshot.png
[C++-shield]: https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white
[C++-url]: https://isocpp.org/
