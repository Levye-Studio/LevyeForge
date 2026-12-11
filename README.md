<div align="center">
  <img src="images/logo.png" alt="Levye Forge" width="120" />
  <h1>Levye Forge</h1>
  <p>A 3D game engine and visual development environment powered by LevyeKit.</p>
  <p><strong>In development — architecture transition</strong></p>
  <a href="https://github.com/Levye-Studio/LevyeKit">LevyeKit</a> · <a href="https://levye.studio">Levye Studio</a> · <a href="https://github.com/Levye-Studio/LevyeForge/tree/legacy/opengl-glfw">Legacy engine</a>
</div>

## About

Levye Forge is an open-source 3D game engine project from Levye Studio. Its new direction is to build an integrated visual editor and game creation workflow on top of LevyeKit, rather than maintain a separate runtime stack.

This branch is the foundation of the redesign. It does not yet contain a runnable editor or engine implementation.

## Architecture

Levye Forge owns scene authoring, editor tools, project workflows and Forge-specific integration. [LevyeKit](https://github.com/Levye-Studio/LevyeKit) supplies the reusable runtime systems. Missing reusable capabilities should be developed upstream in LevyeKit.

See [Architecture](Docs/Architecture.md) and [Roadmap](Docs/Roadmap.md).

## Repository structure

| Directory | Purpose |
| --- | --- |
| Editor/ | Visual editor and authoring tools |
| Runtime/ | Forge-specific LevyeKit integration |
| Projects/ | Game project templates |
| Assets/ | Editor resources |
| Docs/ | Architecture and development documentation |
| images/ | Repository branding |

## Planned capabilities

- 3D scene viewport, hierarchy and component inspector.
- Asset browsing and scene serialization.
- Edit and play workflows with C++ gameplay development.
- Project creation, builds and exports through LevyeKit.

Platform and module support will depend on the corresponding LevyeKit capabilities. These are goals, not implemented features.

## Getting started

There is no buildable application on this branch yet. Build instructions will be added when the first editor foundation is implemented.

## Original implementation

The original OpenGL/GLFW engine, editor, dependencies, demos and history remain available on the [legacy/opengl-glfw branch](https://github.com/Levye-Studio/LevyeForge/tree/legacy/opengl-glfw). Its documentation and build instructions remain there.

## License

Apache License 2.0. See [LICENSE](LICENSE).

## Studio

Developed by [Levye Studio](https://levye.studio).
