
#include "EditorTheme.hpp"

#include <imgui.h>

namespace {

constexpr ImVec4 RGB(unsigned int hex, float alpha = 1.0f) {
  return ImVec4(((hex >> 16) & 0xFF) / 255.0f, ((hex >> 8) & 0xFF) / 255.0f,
                (hex & 0xFF) / 255.0f, alpha);
}

} // namespace

namespace Forge {

void EditorTheme::Apply() {
  ImGui::StyleColorsDark();

  auto &style = ImGui::GetStyle();
  auto *colors = style.Colors;

  // Geometry
  style.WindowRounding = 3.0f;
  style.ChildRounding = 3.0f;
  style.FrameRounding = 3.0f;
  style.PopupRounding = 3.0f;
  style.ScrollbarRounding = 4.0f;
  style.GrabRounding = 3.0f;
  style.TabRounding = 3.0f;

  // Spacing
  style.WindowPadding = ImVec2(10.0f, 10.0f);
  style.FramePadding = ImVec2(8.0f, 5.0f);
  style.ItemSpacing = ImVec2(8.0f, 6.0f);
  style.ItemInnerSpacing = ImVec2(6.0f, 4.0f);

  // Borders
  style.WindowBorderSize = 1.0f;
  style.ChildBorderSize = 1.0f;
  style.PopupBorderSize = 1.0f;
  style.FrameBorderSize = 0.0f;

  // Text
  colors[ImGuiCol_Text] = RGB(0xE1E5EB);
  colors[ImGuiCol_TextDisabled] = RGB(0x9099A8);

  // Backgrounds
  colors[ImGuiCol_WindowBg] = RGB(0x22252B);
  colors[ImGuiCol_ChildBg] = RGB(0x181A1E);
  colors[ImGuiCol_PopupBg] = RGB(0x22252B);
  colors[ImGuiCol_MenuBarBg] = RGB(0x22252B);

  // Borders
  colors[ImGuiCol_Border] = RGB(0x3C414B);
  colors[ImGuiCol_BorderShadow] = RGB(0x000000, 0.0f);

  // Frames
  colors[ImGuiCol_FrameBg] = RGB(0x181A1E);
  colors[ImGuiCol_FrameBgHovered] = RGB(0x343C48);
  colors[ImGuiCol_FrameBgActive] = RGB(0x344C68);

  // Title bars
  colors[ImGuiCol_TitleBg] = RGB(0x22252B);
  colors[ImGuiCol_TitleBgActive] = RGB(0x2C3038);
  colors[ImGuiCol_TitleBgCollapsed] = RGB(0x181A1E);

  // Buttons
  colors[ImGuiCol_Button] = RGB(0x2C3038);
  colors[ImGuiCol_ButtonHovered] = RGB(0x344C68);
  colors[ImGuiCol_ButtonActive] = RGB(0x5688C7);

  // Selection
  colors[ImGuiCol_Header] = RGB(0x344C68);
  colors[ImGuiCol_HeaderHovered] = RGB(0x405D7E);
  colors[ImGuiCol_HeaderActive] = RGB(0x5688C7);

  // Controls
  colors[ImGuiCol_CheckMark] = RGB(0x5688C7);
  colors[ImGuiCol_SliderGrab] = RGB(0x5688C7);
  colors[ImGuiCol_SliderGrabActive] = RGB(0x79A4D8);

  // Scrollbars
  colors[ImGuiCol_ScrollbarBg] = RGB(0x181A1E);
  colors[ImGuiCol_ScrollbarGrab] = RGB(0x3C414B);
  colors[ImGuiCol_ScrollbarGrabHovered] = RGB(0x505866);
  colors[ImGuiCol_ScrollbarGrabActive] = RGB(0x687487);

  // Separators
  colors[ImGuiCol_Separator] = RGB(0x3C414B);
  colors[ImGuiCol_SeparatorHovered] = RGB(0x5688C7);
  colors[ImGuiCol_SeparatorActive] = RGB(0x5688C7);

  // Resize handles
  colors[ImGuiCol_ResizeGrip] = RGB(0x5688C7, 0.2f);
  colors[ImGuiCol_ResizeGripHovered] = RGB(0x5688C7, 0.7f);
  colors[ImGuiCol_ResizeGripActive] = RGB(0x5688C7);

#if defined(LEVYE_WITH_IMGUI_DOCKING)

  ImGuiStyle &dockStyle = ImGui::GetStyle();

  dockStyle.TabRounding = 3.0f;
  dockStyle.TabBorderSize = 0.0f;
  dockStyle.TabBarBorderSize = 1.0f;
  dockStyle.DockingSeparatorSize = 2.0f;

  ImVec4 *dockColors = dockStyle.Colors;

  // Inactive tab
  dockColors[ImGuiCol_Tab] = ImVec4(0.133f, 0.145f, 0.169f, 1.0f);

  // Hovered tab
  dockColors[ImGuiCol_TabHovered] = ImVec4(0.220f, 0.255f, 0.310f, 1.0f);

  // Selected tab
  dockColors[ImGuiCol_TabSelected] = ImVec4(0.173f, 0.188f, 0.220f, 1.0f);

  // Selected tab accent
  dockColors[ImGuiCol_TabSelectedOverline] =
      ImVec4(0.337f, 0.533f, 0.780f, 1.0f);

  // Unfocused tabs
  dockColors[ImGuiCol_TabDimmed] = ImVec4(0.110f, 0.122f, 0.145f, 1.0f);

  dockColors[ImGuiCol_TabDimmedSelected] = ImVec4(0.173f, 0.188f, 0.220f, 1.0f);

  dockColors[ImGuiCol_TabDimmedSelectedOverline] =
      ImVec4(0.235f, 0.255f, 0.294f, 1.0f);

  dockColors[ImGuiCol_DockingPreview] = ImVec4(0.337f, 0.533f, 0.780f, 0.35f);

  dockColors[ImGuiCol_DockingEmptyBg] = ImVec4(0.094f, 0.102f, 0.118f, 1.0f);

#endif
}

} // namespace Forge
