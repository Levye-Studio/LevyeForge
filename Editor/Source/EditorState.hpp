#pragma once

#include <cstdint>

#include "Panels/OpenProjectDialog.hpp"
#include "Project/ProjectContext.hpp"
#include "Settings/EditorSettings.hpp"
#include "Viewport/EditorCamera.hpp"
#include "Viewport/SceneViewport.hpp"

namespace Forge {

enum class EditorTool : std::uint8_t { Select, Move, Rotate, Scale };

struct EditorState {
  std::uint64_t frameCount = 0;
  std::uint32_t reloadCount = 0;

  float deltaTime = 0.0f;

  bool showAbout = false;

  EditorTool activeTool = EditorTool::Select;

  EditorSettings settings{};

  ViewportState viewport{};

  EditorCameraState editorCamera{};

  ProjectContext project{};

  Forge::OpenProjectDialogState openProjectDialog{};

  bool showImGuiDemo = false;

  bool settingsLoaded = false;
  bool showPreferences = false;

  bool showSceneView = true;

  bool viewportHovered = false;
  bool viewportFocused = false;

  bool resetWorkspaceRequested = false;

  float viewportWidth = 0.0f;
  float viewportHeight = 0.0f;
};

} // namespace Forge