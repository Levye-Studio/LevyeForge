#include "FileDialog.hpp"

#include <memory>
#include <nfd.h>
#include <string>

namespace Forge {

namespace {

class NfdSession {
public:
  NfdSession() : m_Initialized(NFD_Init() == NFD_OKAY) {}

  ~NfdSession() {
    if (m_Initialized) {
      NFD_Quit();
    }
  }

  NfdSession(const NfdSession &) = delete;
  NfdSession &operator=(const NfdSession &) = delete;

  [[nodiscard]]
  bool IsInitialized() const noexcept {
    return m_Initialized;
  }

private:
  bool m_Initialized = false;
};

struct NfdPathDeleter {
  void operator()(nfdu8char_t *path) const {
    if (path) {
      NFD_FreePathU8(path);
    }
  }
};

using NfdPath = std::unique_ptr<nfdu8char_t, NfdPathDeleter>;

std::string GetNativeError() {
  const char *error = NFD_GetError();

  return error ? std::string(error) : "Unknown native file dialog error.";
}

std::string ToUtf8(const std::filesystem::path &path) {
  const auto value = path.u8string();

  return std::string(value.begin(), value.end());
}

const char *OptionalString(const std::string &value) {
  return value.empty() ? nullptr : value.c_str();
}

std::vector<nfdu8filteritem_t>
CreateFilters(const std::vector<FileDialogFilter> &filters) {
  std::vector<nfdu8filteritem_t> nativeFilters;

  nativeFilters.reserve(filters.size());

  for (const auto &filter : filters) {
    nativeFilters.push_back({filter.name.c_str(), filter.extensions.c_str()});
  }

  return nativeFilters;
}

FileDialogResult MakeError(const std::string &message) {
  return {FileDialogStatus::Error, {}, message};
}

FileDialogResult MakeResult(nfdresult_t result, nfdu8char_t *rawPath) {
  if (result == NFD_OKAY) {
    NfdPath path(rawPath);

    if (!path || path.get()[0] == '\0') {
      return MakeError("Native dialog returned an empty path.");
    }

    return {FileDialogStatus::Selected,
            std::filesystem::path(
                std::u8string(reinterpret_cast<const char8_t *>(path.get()))),
            {}};
  }

  if (result == NFD_CANCEL) {
    return {FileDialogStatus::Cancelled, {}, {}};
  }

  return MakeError(GetNativeError());
}

} // namespace

FileDialogResult
FileDialog::OpenFile(const std::vector<FileDialogFilter> &filters,
                     const std::filesystem::path &defaultDirectory) {
  NfdSession session;

  if (!session.IsInitialized()) {
    return MakeError(GetNativeError());
  }

  const auto nativeFilters = CreateFilters(filters);

  const auto directory = ToUtf8(defaultDirectory);

  nfdu8char_t *selectedPath = nullptr;

  const nfdresult_t result = NFD_OpenDialogU8(
      &selectedPath, nativeFilters.empty() ? nullptr : nativeFilters.data(),
      static_cast<nfdfiltersize_t>(nativeFilters.size()),
      OptionalString(directory));

  return MakeResult(result, selectedPath);
}

FileDialogResult
FileDialog::OpenDirectory(const std::filesystem::path &defaultDirectory) {
  NfdSession session;

  if (!session.IsInitialized()) {
    return MakeError(GetNativeError());
  }

  const auto directory = ToUtf8(defaultDirectory);

  nfdu8char_t *selectedPath = nullptr;

  const nfdresult_t result =
      NFD_PickFolderU8(&selectedPath, OptionalString(directory));

  return MakeResult(result, selectedPath);
}

FileDialogResult
FileDialog::SaveFile(const std::vector<FileDialogFilter> &filters,
                     const std::filesystem::path &defaultDirectory,
                     const std::string &defaultFilename) {
  NfdSession session;

  if (!session.IsInitialized()) {
    return MakeError(GetNativeError());
  }

  const auto nativeFilters = CreateFilters(filters);

  const auto directory = ToUtf8(defaultDirectory);

  nfdu8char_t *selectedPath = nullptr;

  const nfdresult_t result = NFD_SaveDialogU8(
      &selectedPath, nativeFilters.empty() ? nullptr : nativeFilters.data(),
      static_cast<nfdfiltersize_t>(nativeFilters.size()),
      OptionalString(directory), OptionalString(defaultFilename));

  return MakeResult(result, selectedPath);
}

} // namespace Forge