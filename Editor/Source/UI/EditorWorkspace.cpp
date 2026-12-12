#include "UI/EditorWorkspace.hpp"

#include <imgui.h>

#if defined(LEVYE_WITH_IMGUI_DOCKING)
#include <imgui_internal.h>
#endif

namespace Forge {

void EditorWorkspace::BuildDefaultLayout(unsigned int dockspaceId, float width,
                                         float height) {
#if defined(LEVYE_WITH_IMGUI_DOCKING)

  ImGui::DockBuilderRemoveNode(dockspaceId);

  ImGui::DockBuilderAddNode(
      dockspaceId,
      static_cast<ImGuiDockNodeFlags>(ImGuiDockNodeFlags_DockSpace) |
          static_cast<ImGuiDockNodeFlags>(
              ImGuiDockNodeFlags_PassthruCentralNode) |
          static_cast<ImGuiDockNodeFlags>(
              ImGuiDockNodeFlags_NoWindowMenuButton) |
          static_cast<ImGuiDockNodeFlags>(ImGuiDockNodeFlags_NoCloseButton));

  ImGui::DockBuilderSetNodeSize(dockspaceId, ImVec2(width, height));

  ImGuiID sceneNode = dockspaceId;
  ImGuiID diagnosticsNode = 0;

  ImGui::DockBuilderSplitNode(sceneNode, ImGuiDir_Right, 0.26f,
                              &diagnosticsNode, &sceneNode);

  ImGui::DockBuilderDockWindow("Scene View", sceneNode);

  ImGui::DockBuilderDockWindow("Diagnostics", diagnosticsNode);

  ImGui::DockBuilderFinish(dockspaceId);

#endif
}

void EditorWorkspace::Draw(bool resetRequested) {
#if defined(LEVYE_WITH_IMGUI_DOCKING)

  const ImGuiViewport *viewport = ImGui::GetMainViewport();

  const float toolbarHeight = ImGui::GetFrameHeight() + 12.0f;

  const float statusBarHeight = ImGui::GetTextLineHeight() + 10.0f;

  const ImVec2 position(viewport->WorkPos.x,
                        viewport->WorkPos.y + toolbarHeight);

  const ImVec2 size(viewport->WorkSize.x,
                    viewport->WorkSize.y - toolbarHeight - statusBarHeight);

  if (size.x <= 0.0f || size.y <= 0.0f) {
    return;
  }

  ImGui::SetNextWindowPos(position);
  ImGui::SetNextWindowSize(size);
  ImGui::SetNextWindowViewport(viewport->ID);

  constexpr ImGuiWindowFlags windowFlags =
      ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
      ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
      ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoSavedSettings |
      ImGuiWindowFlags_NoBackground;

  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

  ImGui::Begin("##ForgeWorkspace", nullptr, windowFlags);

  ImGui::PopStyleVar(3);

  const ImGuiID dockspaceId = ImGui::GetID("ForgeMainDockspace");

  if (resetRequested || ImGui::DockBuilderGetNode(dockspaceId) == nullptr) {

    BuildDefaultLayout(dockspaceId, size.x, size.y);
  }

  const ImGuiDockNodeFlags dockspaceFlags =
      static_cast<ImGuiDockNodeFlags>(ImGuiDockNodeFlags_PassthruCentralNode) |
      static_cast<ImGuiDockNodeFlags>(ImGuiDockNodeFlags_NoWindowMenuButton) |
      static_cast<ImGuiDockNodeFlags>(ImGuiDockNodeFlags_NoCloseButton);

  ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), dockspaceFlags);

  ImGui::End();

#endif
}

} // namespace Forge