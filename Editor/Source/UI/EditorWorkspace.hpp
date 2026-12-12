#pragma once

namespace Forge {

class EditorWorkspace {
public:
  static void Draw(bool resetRequested = false);

private:
  static void BuildDefaultLayout(unsigned int dockspaceId, float width,
                                 float height);
};

} // namespace Forge