#include "EditorSettings.hpp"

#include <Levye/LevyeKit.hpp>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <system_error>

namespace {

constexpr const char *SettingsPath = "Config/EditorSettings.yaml";

constexpr int SettingsVersion = 1;

} // namespace

namespace Forge {

bool EditorSettingsStore::Load(EditorSettings &settings) {
  using namespace Levye;

  if (!Serialization::Available()) {
    Log::Warning("Editor settings: serialization unavailable.");
    return false;
  }

  std::error_code error;

  const bool exists = std::filesystem::exists(SettingsPath, error);

  if (error) {
    Log::Error("Editor settings: failed to inspect file.");
    return false;
  }

  if (!exists) {
    Reset(settings);

    Log::Info("Editor settings: creating defaults.");

    return Save(settings);
  }

  const auto document = Serialization::Load(SettingsPath);

  if (document == InvalidDocumentHandle) {
    Log::Error("Editor settings: failed to load document.");
    return false;
  }

  EditorSettings loaded{};

  const bool supportedVersion =
      Serialization::GetInt(document, "editor.version", -1) == SettingsVersion;

  const bool success =
      supportedVersion && Serialization::Read(document, "editor", loaded);

  Serialization::Destroy(document);

  if (!success) {
    Log::Warning("Editor settings: invalid or unsupported document.");

    return false;
  }

  Validate(loaded);

  settings = loaded;

  Log::Info("Editor settings loaded.");

  return true;
}

bool EditorSettingsStore::Save(const EditorSettings &settings) {
  using namespace Levye;

  if (!Serialization::Available()) {
    Log::Warning("Editor settings: serialization unavailable.");
    return false;
  }

  EditorSettings validated = settings;

  Validate(validated);

  const auto document = Serialization::Create();

  if (document == InvalidDocumentHandle) {
    Log::Error("Editor settings: document creation failed.");
    return false;
  }

  const bool success = Serialization::Write(document, "editor", validated) &&
                       Serialization::Save(document, SettingsPath);

  Serialization::Destroy(document);

  if (success) {
    Log::Info("Editor settings saved.");
  } else {
    Log::Error("Editor settings: save failed.");
  }

  return success;
}

void EditorSettingsStore::Reset(EditorSettings &settings) {
  settings = EditorSettings{};
}

void EditorSettingsStore::Validate(EditorSettings &settings) {
  settings.version = SettingsVersion;

  if (!std::isfinite(settings.cameraMoveSpeed)) {
    settings.cameraMoveSpeed = 5.0f;
  }

  if (!std::isfinite(settings.cameraLookSensitivity)) {
    settings.cameraLookSensitivity = 0.15f;
  }

  settings.cameraMoveSpeed = std::clamp(settings.cameraMoveSpeed, 0.1f, 100.0f);

  settings.cameraLookSensitivity =
      std::clamp(settings.cameraLookSensitivity, 0.01f, 2.0f);
}

} // namespace Forge