#include "PreferencesPanel.hpp"

#include "../Settings/EditorSettings.hpp"

#include <imgui.h>

namespace Forge {

void PreferencesPanel::Draw(EditorState &state) {
  if (!state.showPreferences) {
    return;
  }

  ImGui::SetNextWindowSize(ImVec2(480.0f, 420.0f), ImGuiCond_FirstUseEver);

  ImGuiWindowFlags flags = ImGuiWindowFlags_None;

#if defined(LEVYE_WITH_IMGUI_DOCKING)
  flags |= ImGuiWindowFlags_NoDocking;
#endif

  if (ImGui::Begin("Preferences", &state.showPreferences, flags)) {
    DrawAppearance(state);

    ImGui::Spacing();

    DrawWorkspace(state);

    ImGui::Spacing();

    DrawViewport(state);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("Restore Defaults")) {
      EditorSettingsStore::Reset(state.settings);
    }

    ImGui::SameLine();

    if (ImGui::Button("Save")) {
      state.settingsLoaded = EditorSettingsStore::Save(state.settings);
    }

    ImGui::SameLine();

    if (ImGui::Button("Close")) {
      state.showPreferences = false;
    }
  }

  ImGui::End();
}

void PreferencesPanel::DrawAppearance(EditorState &state) {
  if (ImGui::CollapsingHeader("Appearance", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::BeginDisabled();

    ImGui::Checkbox("Dark theme", &state.settings.darkTheme);

    ImGui::EndDisabled();

    ImGui::TextDisabled("Additional themes are not implemented.");
  }
}

void PreferencesPanel::DrawWorkspace(EditorState &state) {
  if (ImGui::CollapsingHeader("Workspace", ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::Checkbox("Show diagnostics", &state.settings.showDiagnostics);
  }
}

void PreferencesPanel::DrawViewport(EditorState &state) {
  if (!ImGui::CollapsingHeader("Viewport", ImGuiTreeNodeFlags_DefaultOpen)) {
    return;
  }

  ImGui::Checkbox("Show grid", &state.settings.showGrid);

  ImGui::SliderFloat("Camera speed", &state.settings.cameraMoveSpeed, 0.1f,
                     100.0f, "%.1f units/s");

  ImGui::SliderFloat("Look sensitivity", &state.settings.cameraLookSensitivity,
                     0.01f, 2.0f, "%.2f deg/px");

  ImGui::Spacing();
  ImGui::Separator();
  ImGui::Spacing();

  ImGui::TextUnformatted("Navigation controls");

  ImGui::Spacing();

  ImGui::TextDisabled("RMB + Mouse: Free look");
  ImGui::TextDisabled("RMB + WASD: Fly");
  ImGui::TextDisabled("RMB + Q/E: Vertical movement");
  ImGui::TextDisabled("Shift: 3x movement speed");
  ImGui::TextDisabled("MMB + Mouse: Pan");
  ImGui::TextDisabled("Shift + LMB: Trackpad pan");
  ImGui::TextDisabled("Alt / Option + LMB: Orbit");
  ImGui::TextDisabled("Mouse wheel: Dolly zoom");
  ImGui::TextDisabled("Home: Reset camera");
  ImGui::TextDisabled("Escape: Cancel navigation");
}

} // namespace Forge