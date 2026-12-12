#include "Project/ProjectContext.hpp"

#include <iostream>

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      std::cerr << "FAIL: " << #condition << " at line " << __LINE__ << '\n';  \
      return 1;                                                                \
    }                                                                          \
  } while (false)

int main() {
  Forge::ProjectContext context{};

  // Default state.
  CHECK(!context.IsOpen());
  CHECK(context.rootDirectory.empty());
  CHECK(context.manifestPath.empty());
  CHECK(context.assetDirectory.empty());
  CHECK(context.name.empty());
  CHECK(context.target.empty());
  CHECK(context.defaultPlatform.empty());

  // Simulated populated context.
  context.status = Forge::ProjectStatus::Open;
  context.rootDirectory = "/tmp/TestProject";
  context.manifestPath = context.rootDirectory / "levye.project";
  context.assetDirectory = context.rootDirectory / "Assets";

  context.name = "Test Project";
  context.target = "TestProject";
  context.defaultPlatform = "desktop";

  CHECK(context.IsOpen());

  // Reset must clear all project information.
  context.Reset();

  CHECK(!context.IsOpen());
  CHECK(context.rootDirectory.empty());
  CHECK(context.manifestPath.empty());
  CHECK(context.assetDirectory.empty());
  CHECK(context.name.empty());
  CHECK(context.target.empty());
  CHECK(context.defaultPlatform.empty());

  // Repeated reset must be safe.
  context.Reset();

  CHECK(!context.IsOpen());

  std::cout << "ProjectContext: All tests passed.\n";

  return 0;
}