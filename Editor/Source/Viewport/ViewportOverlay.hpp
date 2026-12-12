#pragma once

#include "../EditorState.hpp"

#include <imgui.h>

namespace Forge {

class ViewportOverlay {
public:
  static void Draw(const EditorState &state, const ImVec2 &position,
                   const ImVec2 &size);

private:
  static void DrawCameraInfo(const EditorState &state, ImDrawList *drawList,
                             const ImVec2 &position);

  static void DrawGridInfo(const EditorState &state, ImDrawList *drawList,
                           const ImVec2 &position, const ImVec2 &size);

  static void DrawLabel(ImDrawList *drawList, const ImVec2 &position,
                        const char *text);

  static constexpr float Margin = 12.0f;
  static constexpr float PaddingX = 8.0f;
  static constexpr float PaddingY = 5.0f;
};

} // namespace Forge