#include "OpenProjectDialog.hpp"

#include "../Platform/FileDialog.hpp"

#include <Levye/LevyeKit.hpp>
#include <imgui.h>

namespace Forge {

void OpenProjectDialog::Request(OpenProjectDialogState &state) {
  state.requested = true;
}

void OpenProjectDialog::ProcessRequest(OpenProjectDialogState &state) {
  if (!state.requested) {
    return;
  }

  state.requested = false;
  state.showResult = false;

  const bool hasPreviousResult =
      state.selection.success || !state.selection.error.empty();

  const auto defaultDirectory = state.selection.success
                                    ? state.selection.rootDirectory
                                    : std::filesystem::path{};

  const auto result =
      FileDialog::OpenFile({{"Levye Project", "project"}}, defaultDirectory);

  if (result.IsCancelled()) {
    state.showResult = hasPreviousResult;
    return;
  }

  if (result.HasError()) {
    state.selection = {};
    state.selection.error = result.error;
    state.showResult = true;

    Levye::Log::Error("Native project selection failed.");

    return;
  }

  state.selection = ProjectPaths::Resolve(result.path);

  state.showResult = true;

  if (!state.selection) {
    Levye::Log::Warning("Invalid project selection.");

    return;
  }

  Levye::Log::Info("Project manifest located.");
}

void OpenProjectDialog::Draw(OpenProjectDialogState &state) {
  if (state.showResult) {
    ImGui::OpenPopup("Open Project");

    state.showResult = false;
  }

  ImGui::SetNextWindowSize(ImVec2(560.0f, 0.0f), ImGuiCond_Appearing);

  if (!ImGui::BeginPopupModal("Open Project", nullptr,
                              ImGuiWindowFlags_AlwaysAutoResize)) {
    return;
  }

  if (state.selection) {
    DrawSelection(state.selection);
  } else {
    ImGui::TextColored(ImVec4(0.90f, 0.35f, 0.35f, 1.0f),
                       "Project selection failed");

    ImGui::Spacing();

    ImGui::TextWrapped("%s", state.selection.error.c_str());
  }

  ImGui::Spacing();
  ImGui::Separator();
  ImGui::Spacing();

  if (ImGui::Button("Browse Again...", ImVec2(130.0f, 0.0f))) {
    Request(state);

    ImGui::CloseCurrentPopup();
  }

  ImGui::SameLine();

  if (ImGui::Button("Close", ImVec2(100.0f, 0.0f))) {
    state.selection = {};

    ImGui::CloseCurrentPopup();
  }

  ImGui::EndPopup();
}

void OpenProjectDialog::DrawSelection(const ProjectPathResult &selection) {
  ImGui::TextColored(ImVec4(0.45f, 0.77f, 0.60f, 1.0f),
                     "Project manifest located");

  ImGui::Spacing();

  ImGui::TextDisabled("Project directory");

  ImGui::TextWrapped("%s", selection.rootDirectory.string().c_str());

  ImGui::Spacing();

  ImGui::TextDisabled("Manifest");

  ImGui::TextWrapped("%s", selection.manifestPath.string().c_str());

  ImGui::Spacing();
  ImGui::Separator();
  ImGui::Spacing();

  ImGui::TextWrapped("Manifest inspection is not yet available. "
                     "The selected project has not been opened.");

  ImGui::Spacing();

  ImGui::BeginDisabled();

  ImGui::Button("Open Project", ImVec2(130.0f, 0.0f));

  ImGui::EndDisabled();
}

bool OpenProjectDialog::IsBlockingInput(const OpenProjectDialogState &state) {
  return state.requested || state.showResult ||
         ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId |
                                         ImGuiPopupFlags_AnyPopupLevel);
}

} // namespace Forge