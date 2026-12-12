#pragma once

#include "../EditorState.hpp"

namespace Forge {

class SceneViewPanel {
public:
  static void Draw(EditorState &state);

  static void ReleaseCursor(EditorState &state);

  static void ResetCamera(EditorState &state);

  static void CancelNavigation(EditorState &state);

private:
  static void CaptureCursor(EditorState &state);

  static void HandleCameraInput(EditorState &state);

  static bool HandlePanInput(EditorState &state);

  static void CancelPan(EditorState &state);

  static bool HandleOrbitInput(EditorState &state);

  static void HandleDollyInput(EditorState &state);

  static void CancelOrbit(EditorState &state);

  static bool HandleNavigationShortcuts(EditorState &state);
};

} // namespace Forge