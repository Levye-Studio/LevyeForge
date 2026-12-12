#pragma once

#include <raylib.h>

namespace Forge {

struct EditorCameraState {
  Camera3D camera{};

  float yaw = 0.0f;
  float pitch = 0.0f;

  bool initialized = false;
  bool freeLookActive = false;

  bool panActive = false;
  bool panWithLeftButton = false;
  bool orbitActive = false;

  bool cursorCaptured = false;
  bool previousNoMouseCursorChange = false;
  bool previousMouseDrawCursor = false;

  Vector2 cursorRestorePosition{};
};

class EditorCamera {
public:
  static void Initialize(EditorCameraState &state);

  static void Reset(EditorCameraState &state);

  static void Rotate(EditorCameraState &state, Vector2 mouseDelta,
                     float sensitivity);

  static Vector3 GetForward(const EditorCameraState &state);

  static const Camera3D &GetCamera(const EditorCameraState &state);

  static void Move(EditorCameraState &state, Vector3 movement, float speed,
                   float deltaTime);

  static Vector3 GetRight(const EditorCameraState &state);

  static Vector3 GetUp(const EditorCameraState &state);

  static void Pan(EditorCameraState &state, Vector2 mouseDelta,
                  float viewportHeight);

  static void Dolly(EditorCameraState &state, float wheelDelta);

  static void Orbit(EditorCameraState &state, Vector2 mouseDelta,
                    float sensitivity);

  static float GetTargetDistance(const EditorCameraState &state);

private:
  static void UpdateTarget(EditorCameraState &state);

  static bool ApplyRotation(EditorCameraState &state, Vector2 mouseDelta,
                            float sensitivity);

  static constexpr float MinTargetDistance = 0.25f;
  static constexpr float MaxTargetDistance = 1000.0f;

  static constexpr float DollySensitivity = 0.15f;
};

} // namespace Forge