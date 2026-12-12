#pragma once

namespace Forge {

class EditorGrid {
public:
  static void Draw();

private:
  static void DrawGround();
  static void DrawAxes();

  static constexpr int HalfExtent = 20;
  static constexpr int MajorInterval = 5;
  static constexpr float CellSize = 1.0f;
  static constexpr float VerticalAxisLength = 5.0f;
};

} // namespace Forge