#pragma once

#include "../EditorState.hpp"

namespace Forge {

class PreferencesPanel {
public:
  static void Draw(EditorState &state);

private:
  static void DrawAppearance(EditorState &state);
  static void DrawWorkspace(EditorState &state);
  static void DrawViewport(EditorState &state);
};

} // namespace Forge