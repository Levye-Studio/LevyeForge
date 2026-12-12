#include "ProjectManager.hpp"

#include <Levye/LevyeKit.hpp>

namespace Forge {

bool ProjectManager::HasOpenProject(const ProjectContext &context) noexcept {
  return context.IsOpen();
}

bool ProjectManager::Close(ProjectContext &context) {
  if (!HasOpenProject(context)) {
    return false;
  }

  context.Reset();

  Levye::Log::Info("Project closed.");

  return true;
}

const ProjectContext &
ProjectManager::GetContext(const ProjectContext &context) noexcept {
  return context;
}

} // namespace Forge