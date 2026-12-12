#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace Forge {

enum class FileDialogStatus { Selected, Cancelled, Error };

struct FileDialogFilter {
  std::string name;
  std::string extensions;
};

struct FileDialogResult {
  FileDialogStatus status = FileDialogStatus::Cancelled;

  std::filesystem::path path;
  std::string error;

  [[nodiscard]]
  bool IsSelected() const noexcept {
    return status == FileDialogStatus::Selected;
  }

  [[nodiscard]]
  bool IsCancelled() const noexcept {
    return status == FileDialogStatus::Cancelled;
  }

  [[nodiscard]]
  bool HasError() const noexcept {
    return status == FileDialogStatus::Error;
  }
};

class FileDialog {
public:
  [[nodiscard]]
  static FileDialogResult
  OpenFile(const std::vector<FileDialogFilter> &filters = {},
           const std::filesystem::path &defaultDirectory = {});

  [[nodiscard]]
  static FileDialogResult
  OpenDirectory(const std::filesystem::path &defaultDirectory = {});

  [[nodiscard]]
  static FileDialogResult
  SaveFile(const std::vector<FileDialogFilter> &filters = {},
           const std::filesystem::path &defaultDirectory = {},
           const std::string &defaultFilename = {});
};

} // namespace Forge