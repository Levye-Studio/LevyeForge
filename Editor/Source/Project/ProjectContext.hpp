#pragma once

#include <filesystem>
#include <string>

namespace Forge {

enum class ProjectStatus { Closed, Open };

struct ProjectContext {
  ProjectStatus status = ProjectStatus::Closed;

  std::filesystem::path rootDirectory;
  std::filesystem::path manifestPath;
  std::filesystem::path assetDirectory;

  std::string name;
  std::string target;
  std::string defaultPlatform;

  [[nodiscard]]
  bool IsOpen() const noexcept {
    return status == ProjectStatus::Open;
  }

  void Reset() { *this = ProjectContext{}; }
};

} // namespace Forge