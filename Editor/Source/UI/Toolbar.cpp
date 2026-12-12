
#include "Toolbar.hpp"

#include <imgui.h>

namespace Forge {

float Toolbar::GetHeight() { return ImGui::GetFrameHeight() + 12.0f; }

const char *Toolbar::GetToolName(EditorTool tool) {
  switch (tool) {
  case EditorTool::Select:
    return "Select";
  case EditorTool::Move:
    return "Move";
  case EditorTool::Rotate:
    return "Rotate";
  case EditorTool::Scale:
    return "Scale";
  }

  return "Unknown";
}

void Toolbar::DrawToolButton(EditorState &state, EditorTool tool,
                             const char *label) {
  const bool selected = state.activeTool == tool;

  if (selected) {
    ImGui::PushStyleColor(ImGuiCol_Button,
                          ImGui::GetStyleColorVec4(ImGuiCol_Header));
  }

  if (ImGui::Button(label, ImVec2(64.0f, 0.0f))) {
    state.activeTool = tool;
  }

  if (selected) {
    ImGui::PopStyleColor();
  }

  if (ImGui::IsItemHovered()) {
    ImGui::SetTooltip("%s tool", label);
  }
}

void Toolbar::DrawTransformTools(EditorState &state) {
  DrawToolButton(state, EditorTool::Select, "Select");

  ImGui::SameLine();
  DrawToolButton(state, EditorTool::Move, "Move");

  ImGui::SameLine();
  DrawToolButton(state, EditorTool::Rotate, "Rotate");

  ImGui::SameLine();
  DrawToolButton(state, EditorTool::Scale, "Scale");
}

void Toolbar::DrawSimulationControls() {
  ImGui::BeginDisabled();

  ImGui::Button("Play", ImVec2(56.0f, 0.0f));

  ImGui::SameLine();
  ImGui::Button("Pause", ImVec2(56.0f, 0.0f));

  ImGui::SameLine();
  ImGui::Button("Stop", ImVec2(56.0f, 0.0f));

  ImGui::EndDisabled();
}

void Toolbar::Draw(EditorState &state) {
  const ImGuiViewport *viewport = ImGui::GetMainViewport();

  const float height = GetHeight();

  ImGui::SetNextWindowPos(viewport->WorkPos);

  ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, height));

  ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
      ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

#if defined(LEVYE_WITH_IMGUI_DOCKING)
  flags |= ImGuiWindowFlags_NoDocking;
#endif

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 6.0f));

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

  if (ImGui::Begin("##ForgeToolbar", nullptr, flags)) {
    DrawTransformTools(state);

    const float spacing = ImGui::GetStyle().ItemSpacing.x;

    const float controlsWidth = 56.0f * 3.0f + spacing * 2.0f;

    const float centerPosition =
        (ImGui::GetWindowWidth() - controlsWidth) * 0.5f;

    ImGui::SameLine();

    if (ImGui::GetCursorPosX() < centerPosition) {
      ImGui::SetCursorPosX(centerPosition);
    }

    DrawSimulationControls();
  }

  ImGui::End();

  ImGui::PopStyleVar(2);
}

} // namespace Forge
