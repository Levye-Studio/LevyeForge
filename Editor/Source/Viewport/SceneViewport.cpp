#include "SceneViewport.hpp"
#include "EditorGrid.hpp"
#include "PreviewScene.hpp"

#include <Levye/LevyeKit.hpp>

#include <algorithm>

namespace Forge {

bool SceneViewport::Resize(ViewportState &viewport, int width, int height) {
  if (width <= 0 || height <= 0) {
    return false;
  }

  width = std::clamp(width, 1, MaxDimension);
  height = std::clamp(height, 1, MaxDimension);

  if (viewport.ready && viewport.width == width && viewport.height == height) {
    return true;
  }

  RenderTexture2D replacement = LoadRenderTexture(width, height);

  if (!IsRenderTextureValid(replacement)) {
    if (replacement.id != 0) {
      UnloadRenderTexture(replacement);
    }

    Levye::Log::Error("Scene viewport: render target creation failed.");

    return false;
  }

  if (viewport.ready) {
    UnloadRenderTexture(viewport.target);
  }

  viewport.target = replacement;
  viewport.width = width;
  viewport.height = height;
  viewport.ready = true;

  return true;
}

void SceneViewport::Render(ViewportState &viewport, const Camera3D &camera,
                           bool showGrid) {
  if (!viewport.ready) {
    return;
  }

  BeginTextureMode(viewport.target);

  ClearBackground(Color{28, 31, 37, 255});

  BeginMode3D(camera);

  if (showGrid) {
    EditorGrid::Draw();
  }

  PreviewScene::Draw();

  EndMode3D();

  EndTextureMode();
}

void SceneViewport::Shutdown(ViewportState &viewport) {
  if (viewport.ready) {
    UnloadRenderTexture(viewport.target);
  }

  viewport = ViewportState{};
}

} // namespace Forge