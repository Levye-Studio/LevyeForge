
#pragma once

#include "../EditorState.hpp"

namespace Forge {

class StatusBar {
public:
  static void Draw(const EditorState &state);

  static float GetHeight();
};

} // namespace Forge
