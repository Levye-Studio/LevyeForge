
#pragma once

#include "../EditorState.hpp"

namespace Forge {

class Toolbar {
public:
  static void Draw(EditorState &state);

  static float GetHeight();

  static const char *GetToolName(EditorTool tool);

private:
  static void DrawToolButton(EditorState &state, EditorTool tool,
                             const char *label);

  static void DrawTransformTools(EditorState &state);
  static void DrawSimulationControls();
};

} // namespace Forge
