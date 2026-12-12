#include "ViewportToolbar.hpp"

#include "../Panels/SceneViewPanel.hpp"

#include <imgui.h>

namespace Forge {

void ViewportToolbar::Draw(EditorState &state) {
  ImGui::PushID("ViewportToolbar");

  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 4.0f));

  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(6.0f, 4.0f));

  DrawProjection(state);

  ImGui::SameLine();

  DrawGridToggle(state);

  ImGui::SameLine();

  DrawResetButton(state);

  ImGui::PopStyleVar(2);

  ImGui::Separator();

  ImGui::PopID();
}

void ViewportToolbar::DrawProjection(const EditorState &state) {
  const char *projection =
      state.editorCamera.camera.projection == CAMERA_ORTHOGRAPHIC
          ? "Orthographic"
          : "Perspective";

  ImGui::BeginDisabled();

  ImGui::Button(projection, ImVec2(110.0f, 0.0f));

  ImGui::EndDisabled();

  if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
    ImGui::SetTooltip("Current camera projection");
  }
}

void ViewportToolbar::DrawGridToggle(EditorState &state) {
  const bool gridVisible = state.settings.showGrid;

  if (gridVisible) {
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.30f, 0.41f, 1.0f));
  }

  if (ImGui::Button("Grid", ImVec2(48.0f, 0.0f))) {
    SceneViewPanel::CancelNavigation(state);

    state.settings.showGrid = !state.settings.showGrid;
  }

  if (gridVisible) {
    ImGui::PopStyleColor();
  }

  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("Toggle editor grid");
  }
}

void ViewportToolbar::DrawResetButton(EditorState &state) {
  if (ImGui::Button("Reset", ImVec2(56.0f, 0.0f))) {
    SceneViewPanel::ResetCamera(state);
  }

  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("Reset editor camera (Home)");
  }
}

} // namespace Forge