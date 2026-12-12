#pragma once

#include <raylib.h>

namespace Forge {

struct ViewportState {
  RenderTexture2D target{};

  int width = 0;
  int height = 0;

  bool ready = false;
};

class SceneViewport {
public:
  static bool Resize(ViewportState &viewport, int width, int height);

  static void Render(ViewportState &viewport, const Camera3D &camera,
                     bool showGrid);

  static void Shutdown(ViewportState &viewport);

private:
  static constexpr int MaxDimension = 4096;
};

} // namespace Forge