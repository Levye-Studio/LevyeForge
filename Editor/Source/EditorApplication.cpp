#include "EditorApplication.hpp"
#include "Panels/DiagnosticsPanel.hpp"
#include "Panels/OpenProjectDialog.hpp"
#include "Panels/PreferencesPanel.hpp"
#include "Panels/SceneViewPanel.hpp"
#include "Settings/EditorSettings.hpp"
#include "UI/EditorTheme.hpp"
#include "UI/EditorWorkspace.hpp"
#include "UI/MenuBar.hpp"
#include "UI/StatusBar.hpp"
#include "UI/Toolbar.hpp"
#include "Viewport/SceneViewport.hpp"

#include <Levye/LevyeKit.hpp>

#include <imgui.h>

namespace Forge {

void EditorApplication::OnLoad(EditorState &state) {
  Levye::Log::Info("Levye Forge started.");

  state.settingsLoaded = EditorSettingsStore::Load(state.settings);

  if (Levye::ImGuiModule::IsAvailable()) {
    EditorTheme::Apply();

    Levye::Log::Info("Forge editor theme applied.");
  }
}

void EditorApplication::OnBeforeReload(EditorState &state) {
  SceneViewPanel::CancelNavigation(state);
  state.openProjectDialog.requested = false;
  Levye::Log::Info("Forge preparing for reloads. ");
}

void EditorApplication::OnAfterReload(EditorState &state) {
  ++state.reloadCount;

  if (Levye::ImGuiModule::IsAvailable()) {
    EditorTheme::Apply();
  }

  Levye::Log::Info("Forge editor reloaded.");
}

void EditorApplication::OnUpdate(EditorState &state, float deltaTime) {
  state.deltaTime = deltaTime;
  ++state.frameCount;

  if (!IsWindowFocused() || IsWindowMinimized()) {

    SceneViewPanel::CancelNavigation(state);
  }

  if (state.openProjectDialog.requested && IsWindowFocused() &&
      !IsWindowMinimized()) {

    SceneViewPanel::CancelNavigation(state);

    Forge::OpenProjectDialog::ProcessRequest(state.openProjectDialog);
  }
}

void EditorApplication::OnFixedUpdate(EditorState &state,
                                      float fixedDeltaTime) {
  (void)state;
  (void)fixedDeltaTime;
}

void EditorApplication::OnDraw(EditorState &state) {
  ClearBackground(Color{24, 26, 30, 255});

  if (!Levye::ImGuiModule::IsAvailable()) {
    SceneViewPanel::CancelNavigation(state);

    DrawText("ImGui is unavailable.", 20, 20, 20, RED);

    return;
  }

  MenuBar::Draw(state);
  Toolbar::Draw(state);
  StatusBar::Draw(state);

  const bool resetWorkspace = state.resetWorkspaceRequested;

  if (resetWorkspace) {
    SceneViewPanel::CancelNavigation(state);

    state.showSceneView = true;
    state.settings.showDiagnostics = true;
  }

  EditorWorkspace::Draw(resetWorkspace);

  state.resetWorkspaceRequested = false;

  SceneViewPanel::Draw(state);

  DiagnosticsPanel::Draw(state);
  PreferencesPanel::Draw(state);

  OpenProjectDialog::Draw(state.openProjectDialog);

#if defined(LEVYE_WITH_IMGUI_DEMO)

  if (state.showImGuiDemo) {
    ImGui::ShowDemoWindow(&state.showImGuiDemo);
  }

#endif
}

void EditorApplication::OnShutdown(EditorState &state) {
  SceneViewPanel::CancelNavigation(state);

  SceneViewport::Shutdown(state.viewport);

  if (state.settingsLoaded) {
    EditorSettingsStore::Save(state.settings);
  }

  Levye::Log::Info("Levye Forge shutdown.");
}

} // namespace Forge