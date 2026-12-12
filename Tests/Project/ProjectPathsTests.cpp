#include "Project/ProjectPaths.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      std::cerr << "FAIL: " << #condition << " at line " << __LINE__ << '\n';  \
      return 1;                                                                \
    }                                                                          \
  } while (false)

struct TemporaryDirectory {
  fs::path path;

  TemporaryDirectory() {
    const auto timestamp =
        std::chrono::steady_clock::now().time_since_epoch().count();

    path = fs::temp_directory_path() /
           ("ForgeProjectPaths-" + std::to_string(timestamp));

    if (!fs::create_directory(path)) {
      throw std::runtime_error("Cannot create test directory.");
    }
  }

  ~TemporaryDirectory() {
    std::error_code error;
    fs::remove_all(path, error);
  }
};

int main() {
  TemporaryDirectory temporary;

  const auto originalWorkingDirectory = fs::current_path();

  const auto project = temporary.path / "Test Project";

  const auto manifest = project / "levye.project";

  const auto emptyDirectory = temporary.path / "Empty";

  const auto unrelatedFile = temporary.path / "README.txt";

  fs::create_directories(project);
  fs::create_directories(emptyDirectory);

  {
    std::ofstream output(manifest);
    output << "[project]\n";
    output << "name = \"Test Project\"\n";
    output << "target = \"TestProject\"\n";
    CHECK(output.good());
  }

  {
    std::ofstream output(unrelatedFile);
    output << "Not a project.";
    CHECK(output.good());
  }

  // 1. Resolve a project directory.
  {
    const auto result = Forge::ProjectPaths::Resolve(project);

    CHECK(result.success);
    CHECK(result.rootDirectory == fs::canonical(project));
    CHECK(result.manifestPath == fs::canonical(manifest));
  }

  // 2. Resolve a manifest directly.
  {
    const auto result = Forge::ProjectPaths::Resolve(manifest);

    CHECK(result.success);
    CHECK(result.rootDirectory == fs::canonical(project));
  }

  // 3. Empty selection.
  CHECK(!Forge::ProjectPaths::Resolve({}));

  // 4. Missing directory.
  CHECK(!Forge::ProjectPaths::Resolve(temporary.path / "Missing"));

  // 5. Directory without manifest.
  CHECK(!Forge::ProjectPaths::Resolve(emptyDirectory));

  // 6. Unrelated file.
  CHECK(!Forge::ProjectPaths::Resolve(unrelatedFile));

  // 7. Path normalization.
  {
    const auto result =
        Forge::ProjectPaths::Resolve(project / ".." / "Test Project");

    CHECK(result.success);
    CHECK(result.rootDirectory == fs::canonical(project));
  }

  // 8. Relative path.
  {
    const auto relativePath = fs::relative(project, fs::current_path());

    const auto result = Forge::ProjectPaths::Resolve(relativePath);

    CHECK(result.success);
  }

  // 9. Working directory remains unchanged.
  CHECK(fs::current_path() == originalWorkingDirectory);

  // 10. Manifest remains untouched.
  {
    std::ifstream input(manifest);

    std::string firstLine;
    std::getline(input, firstLine);

    CHECK(firstLine == "[project]");
  }

  std::cout << "ProjectPaths: All tests passed.\n";

  return 0;
}