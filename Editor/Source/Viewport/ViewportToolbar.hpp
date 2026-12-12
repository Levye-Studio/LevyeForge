#pragma once

#include "../EditorState.hpp"

namespace Forge {

class ViewportToolbar {
public:
  static void Draw(EditorState &state);

private:
  static void DrawProjection(const EditorState &state);

  static void DrawGridToggle(EditorState &state);

  static void DrawResetButton(EditorState &state);
};

} // namespace Forge