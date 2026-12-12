#pragma once

#include <filesystem>
#include <string>

namespace Forge {

struct ProjectPathResult {
  bool success = false;

  std::filesystem::path rootDirectory;
  std::filesystem::path manifestPath;

  std::string error;

  [[nodiscard]]
  explicit operator bool() const noexcept {
    return success;
  }
};

class ProjectPaths {
public:
  [[nodiscard]]
  static ProjectPathResult Resolve(const std::filesystem::path &selectedPath);
};

} // namespace Forge