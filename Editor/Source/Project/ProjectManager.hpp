#pragma once

#include "ProjectContext.hpp"

namespace Forge {

class ProjectManager {
public:
  [[nodiscard]]
  static bool HasOpenProject(const ProjectContext &context) noexcept;

  [[nodiscard]]
  static bool Close(ProjectContext &context);

  [[nodiscard]]
  static const ProjectContext &
  GetContext(const ProjectContext &context) noexcept;
};

} // namespace Forge