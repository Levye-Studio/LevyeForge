#include "PreviewScene.hpp"

#include <raylib.h>

namespace Forge {

void PreviewScene::Draw() {
  DrawBox();
  DrawSpherePrimitive();
  DrawCylinderPrimitive();
  DrawCone();
  DrawPlatform();
}

void PreviewScene::DrawBox() {
  constexpr Vector3 position{0.0f, 1.0f, 0.0f};

  DrawCube(position, 2.0f, 2.0f, 2.0f, Color{100, 120, 145, 255});

  DrawCubeWires(position, 2.0f, 2.0f, 2.0f, Color{175, 190, 210, 255});
}

void PreviewScene::DrawSpherePrimitive() {
  constexpr Vector3 position{-4.0f, 1.0f, 0.0f};

  constexpr float radius = 1.0f;

  DrawSphereEx(position, radius, 16, 24, Color{110, 155, 130, 255});

  DrawSphereWires(position, radius + 0.002f, 16, 24, Color{180, 210, 190, 255});
}

void PreviewScene::DrawCylinderPrimitive() {
  constexpr Vector3 position{4.0f, 0.0f, 0.0f};

  DrawCylinder(position, 0.8f, 0.8f, 2.5f, 24, Color{165, 135, 90, 255});

  DrawCylinderWires(position, 0.802f, 0.802f, 2.5f, 24,
                    Color{220, 195, 150, 255});
}

void PreviewScene::DrawCone() {
  constexpr Vector3 position{-2.0f, 0.0f, 4.0f};

  DrawCylinder(position, 0.0f, 1.0f, 2.5f, 24, Color{145, 115, 165, 255});

  DrawCylinderWires(position, 0.002f, 1.002f, 2.5f, 24,
                    Color{200, 175, 220, 255});
}

void PreviewScene::DrawPlatform() {
  constexpr Vector3 position{3.0f, 0.25f, 4.0f};

  DrawCube(position, 3.0f, 0.5f, 2.0f, Color{85, 100, 110, 255});

  DrawCubeWires(position, 3.0f, 0.5f, 2.0f, Color{150, 170, 185, 255});
}

} // namespace Forge