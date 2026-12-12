
#pragma once

#include "../EditorState.hpp"

namespace Forge {

class MenuBar {
public:
  static void Draw(EditorState &state);

private:
  static void DrawFileMenu(EditorState &state);
  static void DrawEditMenu(EditorState &state);
  static void DrawViewMenu(EditorState &state);
  static void DrawProjectMenu();
  static void DrawToolsMenu();
  static void DrawHelpMenu(EditorState &state);

  static void DrawAboutDialog(EditorState &state);
};

} // namespace Forge
