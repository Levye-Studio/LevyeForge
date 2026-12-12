#pragma once

#include "EditorCamera.hpp"

#include <imgui.h>

namespace Forge {

class OrientationGizmo {
public:
  static void Draw(const EditorCameraState &camera, ImDrawList *drawList,
                   const ImVec2 &viewportPosition, const ImVec2 &viewportSize);

private:
  struct AxisMarker {
    ImVec2 position{};
    float depth = 0.0f;
    ImU32 color = 0;
    const char *label = nullptr;
    bool positive = false;
  };

  static AxisMarker ProjectAxis(Vector3 axis, Vector3 right, Vector3 up,
                                Vector3 forward, const ImVec2 &center,
                                ImU32 color, const char *label, bool positive);

  static void DrawMarker(ImDrawList *drawList, const AxisMarker &marker);

  static constexpr float Margin = 12.0f;
  static constexpr float Radius = 44.0f;
  static constexpr float AxisLength = 29.0f;
  static constexpr float MarkerRadius = 9.0f;
};

} // namespace Forge