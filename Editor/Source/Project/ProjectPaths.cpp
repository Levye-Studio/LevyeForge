#include "ProjectPaths.hpp"

#include <system_error>

namespace Forge {

namespace fs = std::filesystem;

ProjectPathResult ProjectPaths::Resolve(const fs::path &selectedPath) {
  ProjectPathResult result{};

  if (selectedPath.empty()) {
    result.error = "No project path selected.";
    return result;
  }

  std::error_code error;

  const auto selectedStatus = fs::symlink_status(selectedPath, error);

  if (error) {
    result.error = "Cannot inspect selected path: " + error.message();

    return result;
  }

  if (fs::is_symlink(selectedStatus) &&
      !fs::is_directory(selectedPath, error)) {

    result.error = "Symbolic-link project manifests "
                   "are not currently supported.";

    return result;
  }

  error.clear();

  const fs::path absolutePath = fs::canonical(selectedPath, error);

  if (error) {
    result.error = "Cannot resolve project path: " + error.message();

    return result;
  }

  const auto status = fs::status(absolutePath, error);

  if (error) {
    result.error = "Cannot inspect project path: " + error.message();

    return result;
  }

  fs::path manifestPath;

  if (fs::is_directory(status)) {
    manifestPath = absolutePath / "levye.project";
  } else if (fs::is_regular_file(status)) {
    if (absolutePath.filename() != "levye.project") {
      result.error = "Selected file is not levye.project.";

      return result;
    }

    manifestPath = absolutePath;
  } else {
    result.error = "Selected path is not a project directory "
                   "or manifest file.";

    return result;
  }

  const auto manifestStatus = fs::status(manifestPath, error);

  if (error) {
    result.error = "Cannot inspect project manifest: " + error.message();

    return result;
  }

  if (!fs::is_regular_file(manifestStatus)) {
    result.error = "No accessible levye.project file found.";

    return result;
  }

  const auto resolvedManifest = fs::canonical(manifestPath, error);

  if (error) {
    result.error = "Cannot resolve project manifest: " + error.message();

    return result;
  }

  if (resolvedManifest != manifestPath) {
    result.error = "Symbolic-link project manifests "
                   "are not currently supported.";

    return result;
  }

  result.rootDirectory = manifestPath.parent_path();
  result.manifestPath = manifestPath;
  result.success = true;

  return result;
}

} // namespace Forge