#include <Levye/Core/Application.hpp>
#include <Levye/HotReload/GameModule.hpp>
#include <Levye/Platform/ExecutablePath.hpp>
#include <Levye/Platform/SharedLibrary.hpp>

#include <filesystem>
#include <imgui.h>
#include <iostream>
#include <string>

int main() {
  const auto executableDirectory = Levye::ExecutablePath::GetDirectory();

  const auto targetDirectory = executableDirectory.parent_path();

  const auto modulePath =
      targetDirectory / "lib" /
      Levye::SharedLibrary::MakeFilename("ForgeEditorModule");

  Levye::GameModule editorModule;

  if (!editorModule.Load(modulePath.string())) {
    std::cerr << "[Forge] Failed to load editor module: " << modulePath << '\n';

    return -1;
  }

  Levye::ApplicationConfig config;

  config.title = "Levye Forge";
  config.width = 1600;
  config.height = 900;
  config.targetFPS = 60;
  config.resizable = true;
  config.vsync = true;
  config.fullscreen = false;
  config.useLogicalDisplay = false;

  const auto configDirectory = std::filesystem::current_path() / "Config";

  std::error_code configError;

  std::filesystem::create_directories(configDirectory, configError);

  if (configError) {
    std::cerr << "Failed to create editor configuration directory: "
              << configError.message() << '\n';

    return 1;
  }

  const std::string layoutPath = (configDirectory / "imgui.ini").string();

  Levye::Application application(config, editorModule);

  if (!application.Initialize()) {
    std::cerr << "[Forge] Failed to initialize application.\n";

    return 1;
  }

  if (application.IsImGuiAvailable()) {
    ImGui::GetIO().IniFilename = layoutPath.c_str();
  }

  application.Run();

  return 0;
}