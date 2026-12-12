
#include "DiagnosticsPanel.hpp"

#include "../UI/Toolbar.hpp"

#include <Levye/LevyeKit.hpp>
#include <imgui.h>
#include <raylib.h>
#include <raymath.h>

namespace Forge {

void DiagnosticsPanel::Draw(EditorState &state) {
  if (!state.settings.showDiagnostics) {
    return;
  }

  const ImGuiViewport *viewport = ImGui::GetMainViewport();

  ImGui::SetNextWindowPos(
      ImVec2(viewport->WorkPos.x + 20.0f,
             viewport->WorkPos.y + Toolbar::GetHeight() + 20.0f),
      ImGuiCond_FirstUseEver);

  ImGui::SetNextWindowSize(ImVec2(360.0f, 420.0f), ImGuiCond_FirstUseEver);

  if (ImGui::Begin("Diagnostics", &state.settings.showDiagnostics)) {
    DrawPerformance(state);
    DrawRuntime(state);
    DrawFramework();
    DrawEditor(state);
  }

  ImGui::End();
}

void DiagnosticsPanel::DrawPerformance(const EditorState &state) {
  if (!ImGui::CollapsingHeader("Performance", ImGuiTreeNodeFlags_DefaultOpen)) {
    return;
  }

  const int fps = GetFPS();

  const ImVec4 fpsColor = fps >= 55   ? ImVec4(0.45f, 0.77f, 0.60f, 1.0f)
                          : fps >= 30 ? ImVec4(0.90f, 0.73f, 0.45f, 1.0f)
                                      : ImVec4(0.90f, 0.48f, 0.48f, 1.0f);

  ImGui::TextColored(fpsColor, "FPS: %d", fps);

  ImGui::Text("Frame time: %.3f ms", state.deltaTime * 1000.0f);

  ImGui::Spacing();
}

void DiagnosticsPanel::DrawRuntime(const EditorState &state) {
  if (!ImGui::CollapsingHeader("Runtime", ImGuiTreeNodeFlags_DefaultOpen)) {
    return;
  }

  ImGui::Text("Frame count: %llu",
              static_cast<unsigned long long>(state.frameCount));

  ImGui::Text("Reload count: %u", static_cast<unsigned>(state.reloadCount));

  ImGui::Text("Window: %d x %d", GetScreenWidth(), GetScreenHeight());

  ImGui::Text("Framebuffer: %d x %d", GetRenderWidth(), GetRenderHeight());

  const Vector2 dpi = GetWindowScaleDPI();

  ImGui::Text("DPI scale: %.2f x %.2f", dpi.x, dpi.y);

  ImGui::Spacing();
}

void DiagnosticsPanel::DrawFramework() {
  if (!ImGui::CollapsingHeader("Framework", ImGuiTreeNodeFlags_DefaultOpen)) {
    return;
  }

  ImGui::TextUnformatted("LevyeKit");

  ImGui::Text("GameAPI: %u", static_cast<unsigned>(Levye::GAME_API_VERSION));

  ImGui::Text("Dear ImGui: %s", ImGui::GetVersion());
  ImGui::Text("raylib: %s", RAYLIB_VERSION);

  const bool imguiAvailable = Levye::ImGuiModule::IsAvailable();

  ImGui::TextColored(imguiAvailable ? ImVec4(0.45f, 0.77f, 0.60f, 1.0f)
                                    : ImVec4(0.90f, 0.48f, 0.48f, 1.0f),
                     "ImGui: %s", imguiAvailable ? "Available" : "Unavailable");

#ifdef IMGUI_HAS_DOCK
  ImGui::TextUnformatted("Docking: Supported");
#else
  ImGui::TextDisabled("Docking: Unavailable");
#endif

  ImGui::Spacing();
}

void DiagnosticsPanel::DrawEditor(const EditorState &state) {
  if (!ImGui::CollapsingHeader("Editor", ImGuiTreeNodeFlags_DefaultOpen)) {
    return;
  }

  ImGui::TextUnformatted("Levye Forge 0.1.0-dev");

  ImGui::Text("Active tool: %s", Toolbar::GetToolName(state.activeTool));

  ImGui::TextUnformatted("Mode: Edit");

  if (state.project.IsOpen()) {
    ImGui::TextUnformatted("Project: Open");

    ImGui::Text("Name: %s", state.project.name.c_str());

    ImGui::Text("Target: %s", state.project.target.c_str());

    ImGui::Text("Platform: %s", state.project.defaultPlatform.c_str());

    ImGui::TextWrapped("Root: %s",
                       state.project.rootDirectory.string().c_str());

    ImGui::TextWrapped("Assets: %s",
                       state.project.assetDirectory.string().c_str());
  } else {
    ImGui::TextUnformatted("Project: Closed");
  }

  ImGui::Separator();

  ImGui::TextUnformatted("Scene View");

  ImGui::Text("Viewport: %.0f x %.0f", state.viewportWidth,
              state.viewportHeight);

  ImGui::Text("Hovered: %s", state.viewportHovered ? "Yes" : "No");

  ImGui::Text("Focused: %s", state.viewportFocused ? "Yes" : "No");

  ImGui::Separator();

  ImGui::TextUnformatted("Render Target");

  ImGui::Text("Status: %s", state.viewport.ready ? "Ready" : "Unavailable");

  ImGui::Text("Resolution: %d x %d", state.viewport.width,
              state.viewport.height);

  ImGui::Text("Framebuffer ID: %u", state.viewport.target.id);

  ImGui::Text("Texture ID: %u", state.viewport.target.texture.id);

  ImGui::Separator();

  ImGui::TextUnformatted("Editor Camera");

  const Camera3D &camera = state.editorCamera.camera;

  ImGui::Text("Position: %.2f, %.2f, %.2f", camera.position.x,
              camera.position.y, camera.position.z);

  ImGui::Text("Target: %.2f, %.2f, %.2f", camera.target.x, camera.target.y,
              camera.target.z);

  ImGui::Text("FOV: %.1f", camera.fovy);

  ImGui::Text("Projection: %s", camera.projection == CAMERA_PERSPECTIVE
                                    ? "Perspective"
                                    : "Orthographic");

  ImGui::Text("Initialized: %s", state.editorCamera.initialized ? "Yes" : "No");

  ImGui::Text("Yaw: %.2f deg", state.editorCamera.yaw * RAD2DEG);

  ImGui::Text("Pitch: %.2f deg", state.editorCamera.pitch * RAD2DEG);

  const char *navigationMode = "Idle";

  if (state.editorCamera.freeLookActive) {
    navigationMode = "Fly / Free Look";
  } else if (state.editorCamera.panActive) {
    navigationMode = state.editorCamera.panWithLeftButton
                         ? "Pan (Trackpad)"
                         : "Pan (Middle Mouse)";
  } else if (state.editorCamera.orbitActive) {
    navigationMode = "Orbit";
  }

  ImGui::Text("Navigation: %s", navigationMode);

  ImGui::Text("Target distance: %.3f",
              EditorCamera::GetTargetDistance(state.editorCamera));

  ImGui::Text("Move speed: %.2f units/s", state.settings.cameraMoveSpeed);

  ImGui::Text("Sensitivity: %.2f deg/px", state.settings.cameraLookSensitivity);

  ImGui::Text("Cursor: %s",
              state.editorCamera.cursorCaptured ? "Captured" : "Released");

  ImGui::Text("Restore position: %.0f, %.0f",
              state.editorCamera.cursorRestorePosition.x,
              state.editorCamera.cursorRestorePosition.y);

  ImGui::TextDisabled("MMB + Mouse: Pan");

  ImGui::TextDisabled("Shift + LMB: Pan (Trackpad)");

  const auto &Editcamera = state.editorCamera;

  const int activeGestures = static_cast<int>(Editcamera.freeLookActive) +
                             static_cast<int>(Editcamera.panActive) +
                             static_cast<int>(Editcamera.orbitActive);

  const bool navigationValid =
      activeGestures <= 1 &&
      Editcamera.cursorCaptured == Editcamera.freeLookActive;

  if (navigationValid) {
    ImGui::TextColored(ImVec4(0.45f, 0.77f, 0.60f, 1.0f),
                       "Navigation state: Valid");
  } else {
    ImGui::TextColored(ImVec4(0.90f, 0.35f, 0.35f, 1.0f),
                       "Navigation state: INVALID");
  }
}

} // namespace Forge
