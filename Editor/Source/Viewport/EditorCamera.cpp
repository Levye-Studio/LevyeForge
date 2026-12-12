#include "EditorCamera.hpp"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace Forge {

void EditorCamera::Initialize(EditorCameraState &state) {
  if (state.initialized) {
    return;
  }

  Reset(state);
}

void EditorCamera::Reset(EditorCameraState &state) {
  state.camera.position = Vector3{13.0f, 10.0f, 15.0f};

  state.camera.target = Vector3{0.0f, 0.0f, 1.5f};

  state.camera.up = Vector3{0.0f, 1.0f, 0.0f};

  state.camera.fovy = 45.0f;
  state.camera.projection = CAMERA_PERSPECTIVE;

  const Vector3 direction = Vector3Normalize(
      Vector3Subtract(state.camera.target, state.camera.position));

  state.yaw = std::atan2(direction.x, direction.z);

  state.pitch = std::asin(std::clamp(direction.y, -1.0f, 1.0f));

  state.initialized = true;
  state.freeLookActive = false;

  state.panActive = false;
  state.panWithLeftButton = false;
  state.orbitActive = false;
}

void EditorCamera::Rotate(EditorCameraState &state, Vector2 mouseDelta,
                          float sensitivity) {
  if (!ApplyRotation(state, mouseDelta, sensitivity)) {
    return;
  }

  UpdateTarget(state);
}

Vector3 EditorCamera::GetForward(const EditorCameraState &state) {
  const float cosPitch = std::cos(state.pitch);

  return Vector3{std::sin(state.yaw) * cosPitch, std::sin(state.pitch),
                 std::cos(state.yaw) * cosPitch};
}

Vector3 EditorCamera::GetRight(const EditorCameraState &state) {
  const Vector3 forward = GetForward(state);

  return Vector3Normalize(
      Vector3CrossProduct(forward, Vector3{0.0f, 1.0f, 0.0f}));
}

Vector3 EditorCamera::GetUp(const EditorCameraState &state) {
  return Vector3Normalize(
      Vector3CrossProduct(GetRight(state), GetForward(state)));
}

void EditorCamera::Pan(EditorCameraState &state, Vector2 mouseDelta,
                       float viewportHeight) {
  if (!state.initialized) {
    return;
  }

  if (!std::isfinite(mouseDelta.x) || !std::isfinite(mouseDelta.y) ||
      !std::isfinite(viewportHeight) || viewportHeight < 1.0f) {
    return;
  }

  const float distance = std::max(
      Vector3Distance(state.camera.position, state.camera.target), 0.01f);

  const float halfFov = state.camera.fovy * DEG2RAD * 0.5f;

  const float visibleHeight = 2.0f * distance * std::tan(halfFov);

  const float unitsPerPixel = visibleHeight / viewportHeight;

  const Vector3 right = GetRight(state);
  const Vector3 up = GetUp(state);

  const Vector3 horizontal = Vector3Scale(right, -mouseDelta.x * unitsPerPixel);

  const Vector3 vertical = Vector3Scale(up, mouseDelta.y * unitsPerPixel);

  const Vector3 displacement = Vector3Add(horizontal, vertical);

  state.camera.position = Vector3Add(state.camera.position, displacement);

  state.camera.target = Vector3Add(state.camera.target, displacement);
}

void EditorCamera::Move(EditorCameraState &state, Vector3 movement, float speed,
                        float deltaTime) {
  if (!state.initialized) {
    return;
  }

  if (!std::isfinite(deltaTime) || !std::isfinite(speed) || deltaTime <= 0.0f ||
      speed <= 0.0f) {
    return;
  }

  // Prevent large movement jumps after stalls.
  deltaTime = std::min(deltaTime, 0.1f);

  const Vector3 forward = GetForward(state);
  const Vector3 right = GetRight(state);

  constexpr Vector3 worldUp{0.0f, 1.0f, 0.0f};

  Vector3 direction{};

  direction = Vector3Add(direction, Vector3Scale(right, movement.x));

  direction = Vector3Add(direction, Vector3Scale(worldUp, movement.y));

  direction = Vector3Add(direction, Vector3Scale(forward, movement.z));

  const float length = Vector3Length(direction);

  if (length <= 0.0001f) {
    return;
  }

  // Prevent faster diagonal movement.
  direction = Vector3Scale(direction, 1.0f / length);

  const Vector3 displacement = Vector3Scale(direction, speed * deltaTime);

  state.camera.position = Vector3Add(state.camera.position, displacement);

  state.camera.target = Vector3Add(state.camera.target, displacement);
}

void EditorCamera::UpdateTarget(EditorCameraState &state) {
  const float distance = std::max(
      Vector3Distance(state.camera.position, state.camera.target), 0.01f);

  const Vector3 forward = GetForward(state);

  state.camera.target =
      Vector3Add(state.camera.position, Vector3Scale(forward, distance));
}

const Camera3D &EditorCamera::GetCamera(const EditorCameraState &state) {
  return state.camera;
}

float EditorCamera::GetTargetDistance(const EditorCameraState &state) {
  return Vector3Distance(state.camera.position, state.camera.target);
}

void EditorCamera::Dolly(EditorCameraState &state, float wheelDelta) {
  if (!state.initialized || !std::isfinite(wheelDelta) || wheelDelta == 0.0f) {
    return;
  }

  const float currentDistance = GetTargetDistance(state);

  const float zoomFactor = std::exp(-wheelDelta * DollySensitivity);

  const float newDistance = std::clamp(currentDistance * zoomFactor,
                                       MinTargetDistance, MaxTargetDistance);

  const Vector3 forward = GetForward(state);

  state.camera.position =
      Vector3Subtract(state.camera.target, Vector3Scale(forward, newDistance));
}

void EditorCamera::Orbit(EditorCameraState &state, Vector2 mouseDelta,
                         float sensitivity) {
  if (!ApplyRotation(state, mouseDelta, sensitivity)) {
    return;
  }

  const float distance = std::max(GetTargetDistance(state), MinTargetDistance);

  state.camera.position = Vector3Subtract(
      state.camera.target, Vector3Scale(GetForward(state), distance));
}

bool EditorCamera::ApplyRotation(EditorCameraState &state, Vector2 mouseDelta,
                                 float sensitivity) {
  if (!state.initialized || !std::isfinite(mouseDelta.x) ||
      !std::isfinite(mouseDelta.y) || !std::isfinite(sensitivity) ||
      sensitivity <= 0.0f) {
    return false;
  }

  const float rotationSpeed = sensitivity * DEG2RAD;

  state.yaw -= mouseDelta.x * rotationSpeed;
  state.pitch -= mouseDelta.y * rotationSpeed;

  constexpr float pitchLimit = 89.0f * DEG2RAD;

  state.pitch = std::clamp(state.pitch, -pitchLimit, pitchLimit);

  state.yaw = std::remainder(state.yaw, 2.0f * PI);

  return true;
}

} // namespace Forge