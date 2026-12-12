#include "ViewportOverlay.hpp"
#include "OrientationGizmo.hpp"

namespace Forge {

void ViewportOverlay::Draw(const EditorState &state, const ImVec2 &position,
                           const ImVec2 &size) {
  if (!state.viewport.ready || size.x < 1.0f || size.y < 1.0f) {
    return;
  }

  ImDrawList *drawList = ImGui::GetWindowDrawList();

  const ImVec2 end(position.x + size.x, position.y + size.y);

  // Prevent overlays from drawing outside
  // the viewport or over its toolbar.
  drawList->PushClipRect(position, end, true);

  DrawCameraInfo(state, drawList, position);

  DrawGridInfo(state, drawList, position, size);

  OrientationGizmo::Draw(state.editorCamera, drawList, position, size);

  drawList->PopClipRect();
}

void ViewportOverlay::DrawCameraInfo(const EditorState &state,
                                     ImDrawList *drawList,
                                     const ImVec2 &position) {
  const bool orthographic =
      state.editorCamera.camera.projection == CAMERA_ORTHOGRAPHIC;

  const char *text = orthographic ? "Orthographic | Editor Camera"
                                  : "Perspective | Editor Camera";

  DrawLabel(drawList, ImVec2(position.x + Margin, position.y + Margin), text);
}

void ViewportOverlay::DrawGridInfo(const EditorState &state,
                                   ImDrawList *drawList, const ImVec2 &position,
                                   const ImVec2 &size) {
  if (!state.settings.showGrid) {
    return;
  }

  const float labelHeight = ImGui::GetFontSize() + PaddingY * 2.0f;

  // Avoid overlapping the top label
  // when the viewport is very short.
  if (size.y < (labelHeight + Margin) * 2.0f) {
    return;
  }

  DrawLabel(
      drawList,
      ImVec2(position.x + Margin, position.y + size.y - labelHeight - Margin),
      "Grid: 1 unit | Major: 5 units");
}

void ViewportOverlay::DrawLabel(ImDrawList *drawList, const ImVec2 &position,
                                const char *text) {
  const ImVec2 textSize = ImGui::CalcTextSize(text);

  const ImVec2 end(position.x + textSize.x + PaddingX * 2.0f,
                   position.y + textSize.y + PaddingY * 2.0f);

  drawList->AddRectFilled(position, end, IM_COL32(24, 26, 30, 220), 4.0f);

  drawList->AddText(ImVec2(position.x + PaddingX, position.y + PaddingY),
                    ImGui::GetColorU32(ImGuiCol_Text), text);
}

} // namespace Forge