#pragma once

namespace Forge {

class PreviewScene {
public:
  static void Draw();

private:
  static void DrawBox();
  static void DrawSpherePrimitive();
  static void DrawCylinderPrimitive();
  static void DrawCone();
  static void DrawPlatform();
};

} // namespace Forge