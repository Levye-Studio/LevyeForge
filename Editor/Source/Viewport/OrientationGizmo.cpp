#include "OrientationGizmo.hpp"

#include <raymath.h>

#include <algorithm>
#include <array>

namespace Forge {

void OrientationGizmo::Draw(const EditorCameraState &camera,
                            ImDrawList *drawList,
                            const ImVec2 &viewportPosition,
                            const ImVec2 &viewportSize) {
  if (!camera.initialized || drawList == nullptr) {
    return;
  }

  // Hide the indicator in small viewports.
  // Leave enough room for the camera label.
  if (viewportSize.x < 360.0f || viewportSize.y < 140.0f) {
    return;
  }

  const ImVec2 center(viewportPosition.x + viewportSize.x - Margin - Radius,

                      viewportPosition.y + Margin + Radius);

  const Vector3 right = EditorCamera::GetRight(camera);

  const Vector3 up = EditorCamera::GetUp(camera);

  const Vector3 forward = EditorCamera::GetForward(camera);

  constexpr ImU32 xColor = IM_COL32(205, 90, 90, 255);

  constexpr ImU32 yColor = IM_COL32(90, 185, 115, 255);

  constexpr ImU32 zColor = IM_COL32(85, 130, 210, 255);

  constexpr ImU32 xNegative = IM_COL32(205, 90, 90, 100);

  constexpr ImU32 yNegative = IM_COL32(90, 185, 115, 100);

  constexpr ImU32 zNegative = IM_COL32(85, 130, 210, 100);

  std::array<AxisMarker, 6> markers = {
      ProjectAxis(Vector3{1, 0, 0}, right, up, forward, center, xColor, "X",
                  true),

      ProjectAxis(Vector3{0, 1, 0}, right, up, forward, center, yColor, "Y",
                  true),

      ProjectAxis(Vector3{0, 0, 1}, right, up, forward, center, zColor, "Z",
                  true),

      ProjectAxis(Vector3{-1, 0, 0}, right, up, forward, center, xNegative,
                  nullptr, false),

      ProjectAxis(Vector3{0, -1, 0}, right, up, forward, center, yNegative,
                  nullptr, false),

      ProjectAxis(Vector3{0, 0, -1}, right, up, forward, center, zNegative,
                  nullptr, false)};

  // Draw distant axes before closer axes.
  std::stable_sort(markers.begin(), markers.end(),
                   [](const AxisMarker &a, const AxisMarker &b) {
                     return a.depth > b.depth;
                   });

  // Background.
  drawList->AddCircleFilled(center, Radius, IM_COL32(24, 26, 30, 220), 48);

  drawList->AddCircle(center, Radius, IM_COL32(60, 65, 75, 255), 48, 1.0f);

  // Draw all axis lines.
  for (const AxisMarker &marker : markers) {
    drawList->AddLine(center, marker.position, marker.color,
                      marker.positive ? 2.0f : 1.0f);
  }

  // Center point.
  drawList->AddCircleFilled(center, 3.0f, IM_COL32(190, 198, 210, 255));

  // Draw endpoints in depth order.
  for (const AxisMarker &marker : markers) {
    DrawMarker(drawList, marker);
  }
}

OrientationGizmo::AxisMarker
OrientationGizmo::ProjectAxis(Vector3 axis, Vector3 right, Vector3 up,
                              Vector3 forward, const ImVec2 &center,
                              ImU32 color, const char *label, bool positive) {
  const float x = Vector3DotProduct(axis, right);

  const float y = Vector3DotProduct(axis, up);

  const float depth = Vector3DotProduct(axis, forward);

  AxisMarker marker{};

  marker.position =
      ImVec2(center.x + x * AxisLength, center.y - y * AxisLength);

  marker.depth = depth;
  marker.color = color;
  marker.label = label;
  marker.positive = positive;

  return marker;
}

void OrientationGizmo::DrawMarker(ImDrawList *drawList,
                                  const AxisMarker &marker) {
  const float radius = marker.positive ? MarkerRadius : MarkerRadius * 0.45f;

  drawList->AddCircleFilled(marker.position, radius, marker.color, 24);

  if (!marker.positive || marker.label == nullptr) {
    return;
  }

  const ImVec2 textSize = ImGui::CalcTextSize(marker.label);

  const ImVec2 textPosition(marker.position.x - textSize.x * 0.5f,

                            marker.position.y - textSize.y * 0.5f);

  drawList->AddText(textPosition, IM_COL32(24, 26, 30, 255), marker.label);
}

} // namespace Forge