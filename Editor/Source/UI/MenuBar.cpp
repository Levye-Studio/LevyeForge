
#include "MenuBar.hpp"
#include "../Panels/OpenProjectDialog.hpp"
#include "../Panels/SceneViewPanel.hpp"
#include "../Project/ProjectManager.hpp"

#include <Levye/LevyeKit.hpp>
#include <imgui.h>

namespace Forge {

void MenuBar::Draw(EditorState &state) {
  if (ImGui::BeginMainMenuBar()) {
    DrawFileMenu(state);
    DrawEditMenu(state);
    DrawViewMenu(state);
    DrawProjectMenu();
    DrawToolsMenu();
    DrawHelpMenu(state);

    ImGui::EndMainMenuBar();
  }

  DrawAboutDialog(state);
}

void MenuBar::DrawFileMenu(EditorState &state) {
  if (!ImGui::BeginMenu("File")) {
    return;
  }

  ImGui::MenuItem("New Project", nullptr, false, false);
  if (ImGui::MenuItem("Open Project...")) {
    Forge::OpenProjectDialog::Request(state.openProjectDialog);
  }
  if (ImGui::MenuItem("Close Project", nullptr, false,
                      Forge::ProjectManager::HasOpenProject(state.project))) {
    if (!Forge::ProjectManager::Close(state.project)) {
      Levye::Log::Warning("No active project to close.");
    }
  }
  ImGui::Separator();

  ImGui::MenuItem("New Scene", nullptr, false, false);
  ImGui::MenuItem("Open Scene", nullptr, false, false);
  ImGui::MenuItem("Save Scene", nullptr, false, false);
  ImGui::MenuItem("Save Scene As", nullptr, false, false);

  ImGui::Separator();

  if (ImGui::MenuItem("Exit")) {
    Levye::Services::RequestQuit();
  }

  ImGui::EndMenu();
}

void MenuBar::DrawEditMenu(EditorState &state) {
  if (!ImGui::BeginMenu("Edit")) {
    return;
  }

  ImGui::MenuItem("Undo", nullptr, false, false);
  ImGui::MenuItem("Redo", nullptr, false, false);

  ImGui::Separator();

  ImGui::MenuItem("Cut", nullptr, false, false);
  ImGui::MenuItem("Copy", nullptr, false, false);
  ImGui::MenuItem("Paste", nullptr, false, false);
  ImGui::MenuItem("Delete", nullptr, false, false);

  ImGui::Separator();

  if (ImGui::MenuItem("Preferences")) {
    state.showPreferences = true;
  }

  ImGui::EndMenu();
}

void MenuBar::DrawViewMenu(EditorState &state) {
  if (!ImGui::BeginMenu("View")) {
    return;
  }

  ImGui::MenuItem("Hierarchy", nullptr, false, false);
  ImGui::MenuItem("Inspector", nullptr, false, false);
  ImGui::MenuItem("Scene View", nullptr, &state.showSceneView);
  ImGui::MenuItem("Game View", nullptr, false, false);
  ImGui::MenuItem("Assets", nullptr, false, false);
  ImGui::MenuItem("Console", nullptr, false, false);

  ImGui::Separator();

  ImGui::MenuItem("Show Grid", nullptr, &state.settings.showGrid);

  ImGui::Separator();

  if (ImGui::MenuItem("Reset Camera", "Home", false, state.showSceneView)) {
    SceneViewPanel::ResetCamera(state);
  }

  ImGui::Separator();

  ImGui::MenuItem("Diagnostics", nullptr, &state.settings.showDiagnostics);

#if defined(LEVYE_WITH_IMGUI_DOCKING)

  ImGui::Separator();

  if (ImGui::MenuItem("Reset Workspace Layout")) {
    state.resetWorkspaceRequested = true;
  }

#endif

  ImGui::EndMenu();
}

void MenuBar::DrawProjectMenu() {
  if (!ImGui::BeginMenu("Project")) {
    return;
  }

  ImGui::MenuItem("Project Settings", nullptr, false, false);
  ImGui::MenuItem("Manage Modules", nullptr, false, false);

  ImGui::Separator();

  ImGui::MenuItem("Build", nullptr, false, false);
  ImGui::MenuItem("Run", nullptr, false, false);
  ImGui::MenuItem("Export", nullptr, false, false);

  ImGui::EndMenu();
}

void MenuBar::DrawToolsMenu() {
  if (!ImGui::BeginMenu("Tools")) {
    return;
  }

  ImGui::MenuItem("Asset Manager", nullptr, false, false);
  ImGui::MenuItem("Performance Profiler", nullptr, false, false);

  ImGui::EndMenu();
}

void MenuBar::DrawHelpMenu(EditorState &state) {
  if (!ImGui::BeginMenu("Help")) {
    return;
  }

  ImGui::MenuItem("Documentation", nullptr, false, false);

#if defined(LEVYE_WITH_IMGUI_DEMO)

  ImGui::MenuItem("ImGui Demo", nullptr, &state.showImGuiDemo);

#else

  ImGui::MenuItem("ImGui Demo", nullptr, false, false);

#endif

  ImGui::Separator();

  if (ImGui::MenuItem("About Levye Forge")) {
    state.showAbout = true;
  }

  ImGui::EndMenu();
}

void MenuBar::DrawAboutDialog(EditorState &state) {
  if (state.showAbout) {
    ImGui::OpenPopup("About Levye Forge");
    state.showAbout = false;
  }

  if (ImGui::BeginPopupModal("About Levye Forge", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::TextUnformatted("Levye Forge");
    ImGui::TextUnformatted("Version 0.1.0-dev");

    ImGui::Separator();

    ImGui::TextUnformatted("Developed by Levye Studio");
    ImGui::TextUnformatted("Powered by LevyeKit");

    ImGui::Text("GameAPI: %u", static_cast<unsigned>(Levye::GAME_API_VERSION));

    ImGui::Spacing();

    ImGui::TextUnformatted("Apache License 2.0");
    ImGui::TextUnformatted("https://levye.studio");

    ImGui::Spacing();

    if (ImGui::Button("Close", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }
}

} // namespace Forge
