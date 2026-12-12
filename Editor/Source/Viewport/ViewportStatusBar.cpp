#include "ViewportStatusBar.hpp"

#include <cstdio>
#include <imgui.h>

namespace Forge {

float ViewportStatusBar::GetHeight() {
  return ImGui::GetTextLineHeight() + 12.0f;
}

const char *ViewportStatusBar::GetNavigationName(const EditorState &state) {
  const auto &camera = state.editorCamera;

  if (camera.freeLookActive) {
    return "Fly / Free Look";
  }

  if (camera.panActive) {
    return "Pan";
  }

  if (camera.orbitActive) {
    return "Orbit";
  }

  return "Idle";
}

const char *ViewportStatusBar::GetProjectionName(const EditorState &state) {
  return state.editorCamera.camera.projection == CAMERA_ORTHOGRAPHIC
             ? "Orthographic"
             : "Perspective";
}

void ViewportStatusBar::Draw(const EditorState &state) {
  const ImVec2 available = ImGui::GetContentRegionAvail();

  const float height = GetHeight();

  if (available.x < 1.0f || available.y < height) {
    return;
  }

  const ImVec2 position = ImGui::GetCursorScreenPos();

  const ImVec2 end(position.x + available.x, position.y + height);

  ImDrawList *drawList = ImGui::GetWindowDrawList();

  drawList->PushClipRect(position, end, true);

  // Background and top border.
  drawList->AddRectFilled(position, end, ImGui::GetColorU32(ImGuiCol_WindowBg));

  drawList->AddLine(position, ImVec2(end.x, position.y),
                    ImGui::GetColorU32(ImGuiCol_Border));

  const float textY = position.y + (height - ImGui::GetTextLineHeight()) * 0.5f;

  constexpr float padding = 8.0f;

  float textX = position.x + padding;

  const ImU32 mutedColor = ImGui::GetColorU32(ImGuiCol_TextDisabled);

  const ImU32 readyColor = IM_COL32(114, 196, 154, 255);

  const ImU32 errorColor = IM_COL32(220, 100, 100, 255);

  const ImU32 activeColor = IM_COL32(101, 150, 223, 255);

  const char *renderStatus = state.viewport.ready ? "Ready" : "Unavailable";

  // Render target status.
  drawList->AddText(ImVec2(textX, textY),
                    state.viewport.ready ? readyColor : errorColor,
                    renderStatus);

  textX += ImGui::CalcTextSize(renderStatus).x + 12.0f;

  // Resolution and projection.
  char viewportInfo[128];

  if (state.viewport.ready) {
    std::snprintf(viewportInfo, sizeof(viewportInfo), "| %d x %d | %s",
                  state.viewport.width, state.viewport.height,
                  GetProjectionName(state));
  } else {
    std::snprintf(viewportInfo, sizeof(viewportInfo), "| %s",
                  GetProjectionName(state));
  }

  const float infoWidth = ImGui::CalcTextSize(viewportInfo).x;

  char navigationInfo[64];

  std::snprintf(navigationInfo, sizeof(navigationInfo), "Navigation: %s",
                GetNavigationName(state));

  const float navigationWidth = ImGui::CalcTextSize(navigationInfo).x;

  const float navigationX = end.x - padding - navigationWidth;

  const bool navigationActive = state.editorCamera.freeLookActive ||
                                state.editorCamera.panActive ||
                                state.editorCamera.orbitActive;

  const bool showNavigation = navigationX >= textX + padding;

  const float leftLimit =
      showNavigation ? navigationX - padding : end.x - padding;

  // Hide optional information rather than
  // overlapping text in narrow viewports.
  if (textX + infoWidth <= leftLimit) {
    drawList->AddText(ImVec2(textX, textY), mutedColor, viewportInfo);
  }

  if (showNavigation) {
    drawList->AddText(ImVec2(navigationX, textY),
                      navigationActive ? activeColor : mutedColor,
                      navigationInfo);
  }

  drawList->PopClipRect();

  // Reserve layout space without creating
  // an interactive navigation surface.
  ImGui::Dummy(ImVec2(available.x, height));
}

} // namespace Forge