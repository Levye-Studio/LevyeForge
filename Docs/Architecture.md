# Architecture

Status: proposed foundation, not implemented.

## Dependency direction

Forge Editor → Forge integration → LevyeKit → underlying libraries and platforms.

LevyeKit must not depend on Forge. Forge should use public LevyeKit APIs and avoid independent runtime implementations. Editor-only state and authoring operations belong in Forge. Reusable runtime capabilities belong upstream in LevyeKit.

## Responsibilities

- Editor: viewport, hierarchy, inspector, asset browser, selection, undo/redo and authoring workflows.
- Runtime: scene-to-runtime integration and Forge-specific adapters, not a second engine core.
- Projects: templates compatible with LevyeKit project workflows.
- Assets: editor resources.

## Decisions pending implementation audit

Dependency acquisition and version pinning, editor host integration, scene schema, ECS integration, serialization, play-mode isolation, scripting lifecycle and platform support must be evaluated against the actual LevyeKit APIs before implementation.
