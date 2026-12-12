#include "SceneViewPanel.hpp"
#include "OpenProjectDialog.hpp"

#include "../Viewport/EditorCamera.hpp"
#include "../Viewport/SceneViewport.hpp"
#include "../Viewport/ViewportOverlay.hpp"
#include "../Viewport/ViewportStatusBar.hpp"
#include "../Viewport/ViewportToolbar.hpp"

#include <Levye/LevyeKit.hpp>

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Forge {

void SceneViewPanel::Draw(EditorState &state) {
  state.viewportHovered = false;
  state.viewportFocused = false;
  state.viewportWidth = 0.0f;
  state.viewportHeight = 0.0f;

  if (!state.showSceneView) {
    CancelNavigation(state);
    return;
  }

  ImGui::SetNextWindowSize(ImVec2(900.0f, 600.0f), ImGuiCond_FirstUseEver);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

  const ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

  bool viewportProcessed = false;

  if (ImGui::Begin("Scene View", &state.showSceneView, flags)) {
    EditorCamera::Initialize(state.editorCamera);

    ViewportToolbar::Draw(state);

    ImVec2 available = ImGui::GetContentRegionAvail();

    const float statusBarHeight = ViewportStatusBar::GetHeight();

    const float itemSpacing = ImGui::GetStyle().ItemSpacing.y;

    available.y = std::max(0.0f, available.y - statusBarHeight - itemSpacing);

    if (available.x >= 1.0f && available.y >= 1.0f) {

      viewportProcessed = true;

      state.viewportWidth = available.x;
      state.viewportHeight = available.y;

      const int width = static_cast<int>(available.x);

      const int height = static_cast<int>(available.y);

      SceneViewport::Resize(state.viewport, width, height);

      const ImVec2 position = ImGui::GetCursorScreenPos();

      ImGui::InvisibleButton("##SceneViewport", available,
                             ImGuiButtonFlags_MouseButtonLeft |
                                 ImGuiButtonFlags_MouseButtonRight |
                                 ImGuiButtonFlags_MouseButtonMiddle);

      state.viewportHovered = ImGui::IsItemHovered();

      state.viewportFocused = ImGui::IsWindowFocused();

      HandleCameraInput(state);

      if (state.viewport.ready) {
        SceneViewport::Render(state.viewport,
                              EditorCamera::GetCamera(state.editorCamera),
                              state.settings.showGrid);
      }

      ImDrawList *drawList = ImGui::GetWindowDrawList();

      const ImVec2 end(position.x + available.x, position.y + available.y);

      if (state.viewport.ready) {
        const ImTextureID textureID =
            (ImTextureID)(intptr_t)state.viewport.target.texture.id;

        drawList->AddImage(textureID, position, end, ImVec2(0, 1),
                           ImVec2(1, 0));

        ViewportOverlay::Draw(state, position, available);
      } else {
        drawList->AddRectFilled(position, end, IM_COL32(28, 31, 37, 255));

        drawList->AddText(ImVec2(position.x + 12.0f, position.y + 12.0f),
                          IM_COL32(220, 100, 100, 255),
                          "Render target unavailable");
      }
    }

    if (!viewportProcessed || !state.showSceneView) {
      CancelNavigation(state);
    }

    ViewportStatusBar::Draw(state);
  }

  ImGui::End();
  ImGui::PopStyleVar();

  if (!viewportProcessed || !state.showSceneView) {
    CancelNavigation(state);
  }
}

void SceneViewPanel::CancelPan(EditorState &state) {
  state.editorCamera.panActive = false;
  state.editorCamera.panWithLeftButton = false;
}

void SceneViewPanel::CancelOrbit(EditorState &state) {
  state.editorCamera.orbitActive = false;
}

bool SceneViewPanel::HandleOrbitInput(EditorState &state) {
  auto &camera = state.editorCamera;
  ImGuiIO &io = ImGui::GetIO();

  if (camera.cursorCaptured || camera.panActive) {
    CancelOrbit(state);
    return false;
  }

  if (camera.orbitActive) {
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
      CancelOrbit(state);
      return true;
    }

    EditorCamera::Orbit(camera, Vector2{io.MouseDelta.x, io.MouseDelta.y},
                        state.settings.cameraLookSensitivity);

    return true;
  }

  if (!state.viewportHovered) {
    return false;
  }

  if (ImGui::IsMouseDown(ImGuiMouseButton_Right) ||
      ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
    return false;
  }

  const bool orbitPressed =
      io.KeyAlt && !io.KeyShift && ImGui::IsMouseClicked(ImGuiMouseButton_Left);

  if (orbitPressed) {
    camera.orbitActive = true;

    // Ignore movement before the gesture.
    return true;
  }

  return false;
}

void SceneViewPanel::HandleDollyInput(EditorState &state) {
  const auto &camera = state.editorCamera;

  if (!state.viewportHovered || camera.cursorCaptured || camera.panActive ||
      camera.orbitActive) {
    return;
  }

  if (ImGui::IsMouseDown(ImGuiMouseButton_Left) ||
      ImGui::IsMouseDown(ImGuiMouseButton_Right) ||
      ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
    return;
  }

  EditorCamera::Dolly(state.editorCamera, ImGui::GetIO().MouseWheel);
}

bool SceneViewPanel::HandlePanInput(EditorState &state) {
  auto &camera = state.editorCamera;
  ImGuiIO &io = ImGui::GetIO();

  if (camera.cursorCaptured) {
    CancelPan(state);
    return false;
  }

  if (camera.panActive) {
    const ImGuiMouseButton button = camera.panWithLeftButton
                                        ? ImGuiMouseButton_Left
                                        : ImGuiMouseButton_Middle;

    if (!ImGui::IsMouseDown(button)) {
      CancelPan(state);
      return true;
    }

    EditorCamera::Pan(camera, Vector2{io.MouseDelta.x, io.MouseDelta.y},
                      state.viewportHeight);

    return true;
  }

  if (!state.viewportHovered) {
    return false;
  }

  if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
    return false;
  }

  const bool middlePressed = ImGui::IsMouseClicked(ImGuiMouseButton_Middle);

  const bool trackpadPressed =
      io.KeyShift && !io.KeyAlt && ImGui::IsMouseClicked(ImGuiMouseButton_Left);

  if (middlePressed || trackpadPressed) {
    camera.panActive = true;

    camera.panWithLeftButton = !middlePressed && trackpadPressed;

    // Ignore movement before the gesture started.
    return true;
  }

  return false;
}

void SceneViewPanel::CaptureCursor(EditorState &state) {
  auto &camera = state.editorCamera;

  if (camera.cursorCaptured) {
    return;
  }

  ImGuiIO &io = ImGui::GetIO();

  // Remember where the gesture started.
  camera.cursorRestorePosition = GetMousePosition();

  // Preserve existing ImGui configuration.
  camera.previousNoMouseCursorChange =
      (io.ConfigFlags & ImGuiConfigFlags_NoMouseCursorChange) != 0;

  camera.previousMouseDrawCursor = io.MouseDrawCursor;

  // Temporarily take ownership of the cursor.
  io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

  io.MouseDrawCursor = false;

  DisableCursor();

  camera.cursorCaptured = true;
  camera.freeLookActive = true;
}

void SceneViewPanel::ReleaseCursor(EditorState &state) {
  auto &camera = state.editorCamera;

  camera.freeLookActive = false;

  if (!camera.cursorCaptured) {
    return;
  }

  EnableCursor();

  // Restore the original position only while
  // the application still owns window focus.
  if (IsWindowFocused()) {
    SetMousePosition(static_cast<int>(camera.cursorRestorePosition.x),
                     static_cast<int>(camera.cursorRestorePosition.y));
  }

  if (ImGui::GetCurrentContext() != nullptr) {
    ImGuiIO &io = ImGui::GetIO();

    if (camera.previousNoMouseCursorChange) {
      io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
    } else {
      io.ConfigFlags &= ~ImGuiConfigFlags_NoMouseCursorChange;
    }

    io.MouseDrawCursor = camera.previousMouseDrawCursor;
  }

  camera.cursorCaptured = false;
}

void SceneViewPanel::HandleCameraInput(EditorState &state) {
  ImGuiIO &io = ImGui::GetIO();

  auto &camera = state.editorCamera;

  if (OpenProjectDialog::IsBlockingInput(state.openProjectDialog)) {

    CancelNavigation(state);
    return;
  }

  const bool inputBlocked =
      !IsWindowFocused() || IsWindowMinimized() || !state.viewportFocused ||
      io.WantTextInput ||
      ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId |
                                      ImGuiPopupFlags_AnyPopupLevel);

  if (inputBlocked) {
    CancelNavigation(state);
    return;
  }

  if (HandleNavigationShortcuts(state)) {
    return;
  }

  // Continue an existing pan gesture.
  if (camera.panActive) {
    HandlePanInput(state);
    return;
  }

  // Continue an existing orbit gesture.
  if (camera.orbitActive) {
    HandleOrbitInput(state);
    return;
  }

  // Start navigation gestures only when
  // free-look capture is not active.
  if (!camera.cursorCaptured) {
    if (HandlePanInput(state)) {
      return;
    }

    if (HandleOrbitInput(state)) {
      return;
    }

    HandleDollyInput(state);
  }

  // Use the native button state while captured.
  if (!IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
    ReleaseCursor(state);
    return;
  }

  const bool gestureStarted = !camera.cursorCaptured && state.viewportHovered &&
                              ImGui::IsMouseClicked(ImGuiMouseButton_Right);

  if (gestureStarted) {
    CaptureCursor(state);
  }

  if (!camera.cursorCaptured) {
    return;
  }

  // Ignore the initial frame because DisableCursor()
  // can reposition the native cursor.
  if (!gestureStarted) {
    const Vector2 mouseDelta = GetMouseDelta();

    if (std::isfinite(mouseDelta.x) && std::isfinite(mouseDelta.y)) {

      EditorCamera::Rotate(camera, mouseDelta,
                           state.settings.cameraLookSensitivity);
    }
  }

  Vector3 movement{};

  if (ImGui::IsKeyDown(ImGuiKey_W)) {
    movement.z += 1.0f;
  }

  if (ImGui::IsKeyDown(ImGuiKey_S)) {
    movement.z -= 1.0f;
  }

  if (ImGui::IsKeyDown(ImGuiKey_A)) {
    movement.x -= 1.0f;
  }

  if (ImGui::IsKeyDown(ImGuiKey_D)) {
    movement.x += 1.0f;
  }

  if (ImGui::IsKeyDown(ImGuiKey_Q)) {
    movement.y -= 1.0f;
  }

  if (ImGui::IsKeyDown(ImGuiKey_E)) {
    movement.y += 1.0f;
  }

  float speed = state.settings.cameraMoveSpeed;

  if (io.KeyShift) {
    speed *= 3.0f;
  }

  EditorCamera::Move(camera, movement, speed, state.deltaTime);
}

void SceneViewPanel::CancelNavigation(EditorState &state) {
  CancelPan(state);
  CancelOrbit(state);
  ReleaseCursor(state);
}

void SceneViewPanel::ResetCamera(EditorState &state) {
  CancelNavigation(state);

  EditorCamera::Reset(state.editorCamera);

  Levye::Log::Info("Editor camera reset.");
}

bool SceneViewPanel::HandleNavigationShortcuts(EditorState &state) {
  const auto &camera = state.editorCamera;

  const bool navigationActive = camera.cursorCaptured ||
                                camera.freeLookActive || camera.panActive ||
                                camera.orbitActive;

  // Always allow cancellation of an active gesture.
  if (navigationActive && ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {

    CancelNavigation(state);
    return true;
  }

  // Camera reset belongs to the viewport.
  const bool canReset = state.viewportHovered || navigationActive;

  if (canReset && ImGui::IsKeyPressed(ImGuiKey_Home, false)) {

    ResetCamera(state);
    return true;
  }

  return false;
}

} // namespace Forge