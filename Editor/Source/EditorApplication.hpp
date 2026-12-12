#pragma once

#include "EditorState.hpp"

namespace Forge {

class EditorApplication {
public:
  static void OnLoad(EditorState &state);

  static void OnBeforeReload(EditorState &state);
  static void OnAfterReload(EditorState &state);

  static void OnUpdate(EditorState &state, float deltaTime);
  static void OnFixedUpdate(EditorState &state, float fixedDeltaTime);

  static void OnDraw(EditorState &state);
  static void OnShutdown(EditorState &state);
};
} // namespace Forge