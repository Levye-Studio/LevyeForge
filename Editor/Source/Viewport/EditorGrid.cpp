#include "EditorGrid.hpp"

#include <raylib.h>

namespace Forge {

namespace {

constexpr Color MinorColor{48, 53, 62, 255};
constexpr Color MajorColor{75, 82, 94, 255};

constexpr Color AxisXColor{205, 90, 90, 255};
constexpr Color AxisYColor{90, 185, 115, 255};
constexpr Color AxisZColor{85, 130, 210, 255};

} // namespace

void EditorGrid::Draw() {
  DrawGround();
  DrawAxes();
}

void EditorGrid::DrawGround() {
  const float extent = HalfExtent * CellSize;

  for (int i = -HalfExtent; i <= HalfExtent; ++i) {

    // World axes are drawn separately.
    if (i == 0) {
      continue;
    }

    const float position = i * CellSize;

    const Color color = i % MajorInterval == 0 ? MajorColor : MinorColor;

    // Lines parallel to the X axis.
    DrawLine3D(Vector3{-extent, 0.0f, position},
               Vector3{extent, 0.0f, position}, color);

    // Lines parallel to the Z axis.
    DrawLine3D(Vector3{position, 0.0f, -extent},
               Vector3{position, 0.0f, extent}, color);
  }
}

void EditorGrid::DrawAxes() {
  const float extent = HalfExtent * CellSize;

  // X axis — red.
  DrawLine3D(Vector3{-extent, 0.0f, 0.0f}, Vector3{extent, 0.0f, 0.0f},
             AxisXColor);

  // Y axis — green.
  DrawLine3D(Vector3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, VerticalAxisLength, 0.0f},
             AxisYColor);

  // Z axis — blue.
  DrawLine3D(Vector3{0.0f, 0.0f, -extent}, Vector3{0.0f, 0.0f, extent},
             AxisZColor);
}

} // namespace Forge