#pragma once

#include "../EditorState.hpp"

namespace Forge {

class ViewportStatusBar {
public:
  static void Draw(const EditorState &state);

  static float GetHeight();

private:
  static const char *GetNavigationName(const EditorState &state);

  static const char *GetProjectionName(const EditorState &state);
};

} // namespace Forge