#pragma once

namespace Forge {

struct EditorSettings {
  int version = 1;

  bool showDiagnostics = true;
  bool darkTheme = true;
  bool showGrid = true;

  float cameraMoveSpeed = 5.0f;
  float cameraLookSensitivity = 0.15f;

  template <typename Archive>
  friend bool Serialize(Archive &archive, EditorSettings &settings) {
    return archive.Field("version", settings.version) &&
           archive.Field("showDiagnostics", settings.showDiagnostics) &&
           archive.Field("darkTheme", settings.darkTheme) &&
           archive.Field("showGrid", settings.showGrid) &&
           archive.Field("cameraMoveSpeed", settings.cameraMoveSpeed) &&
           archive.Field("cameraLookSensitivity",
                         settings.cameraLookSensitivity);
  }
};

class EditorSettingsStore {
public:
  static bool Load(EditorSettings &settings);
  static bool Save(const EditorSettings &settings);

  static void Reset(EditorSettings &settings);

private:
  static void Validate(EditorSettings &settings);
};

} // namespace Forge