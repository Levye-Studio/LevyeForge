#pragma once

#include "../Project/ProjectPaths.hpp"

namespace Forge {

struct OpenProjectDialogState {
  bool requested = false;
  bool showResult = false;

  ProjectPathResult selection{};
};

class OpenProjectDialog {
public:
  static void Request(OpenProjectDialogState &state);

  static void ProcessRequest(OpenProjectDialogState &state);

  static void Draw(OpenProjectDialogState &state);

  [[nodiscard]]
  static bool IsBlockingInput(const OpenProjectDialogState &state);

private:
  static void DrawSelection(const ProjectPathResult &selection);
};

} // namespace Forge