
#include "StatusBar.hpp"
#include "Toolbar.hpp"

#include <imgui.h>
#include <raylib.h>

#include <cstdio>

namespace Forge {

float StatusBar::GetHeight() { return ImGui::GetTextLineHeight() + 10.0f; }

void StatusBar::Draw(const EditorState &state) {
  const ImGuiViewport *viewport = ImGui::GetMainViewport();

  const float height = GetHeight();

  ImGui::SetNextWindowPos(
      ImVec2(viewport->Pos.x, viewport->Pos.y + viewport->Size.y - height));

  ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, height));

  ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
      ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

#if defined(LEVYE_WITH_IMGUI_DOCKING)
  flags |= ImGuiWindowFlags_NoDocking;
#endif

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 5.0f));

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

  if (ImGui::Begin("##ForgeStatusBar", nullptr, flags)) {
    ImGui::TextColored(ImVec4(0.45f, 0.77f, 0.60f, 1.0f), "Ready");

    ImGui::SameLine();
    ImGui::TextDisabled("|");

    ImGui::SameLine();
    ImGui::Text("Tool: %s", Toolbar::GetToolName(state.activeTool));

    ImGui::SameLine();
    ImGui::TextDisabled("|");

    ImGui::SameLine();

    if (state.project.IsOpen()) {
      ImGui::Text("Project: %s", state.project.name.c_str());
    } else {
      ImGui::TextUnformatted("No project open");
    }

    char performance[128];

    std::snprintf(performance, sizeof(performance),
                  "Levye Forge 0.1.0-dev | %d FPS | %.2f ms", GetFPS(),
                  state.deltaTime * 1000.0f);

    const float textWidth = ImGui::CalcTextSize(performance).x;

    const float rightPosition =
        ImGui::GetWindowWidth() - textWidth - ImGui::GetStyle().WindowPadding.x;

    ImGui::SameLine();

    if (rightPosition >= ImGui::GetCursorPosX()) {
      ImGui::SetCursorPosX(rightPosition);
      ImGui::TextDisabled("%s", performance);
    }
  }

  ImGui::End();

  ImGui::PopStyleVar(2);
}

} // namespace Forge
