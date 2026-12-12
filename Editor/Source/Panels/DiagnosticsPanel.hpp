
#pragma once

#include "../EditorState.hpp"

namespace Forge {

class DiagnosticsPanel {
public:
  static void Draw(EditorState &state);

private:
  static void DrawPerformance(const EditorState &state);
  static void DrawRuntime(const EditorState &state);
  static void DrawFramework();
  static void DrawEditor(const EditorState &state);
};

} // namespace Forge
