#include "Platform/FileDialog.hpp"

#include <iostream>
#include <string>

void PrintResult(const Forge::FileDialogResult &result) {
  if (result.IsSelected()) {
    std::cout << "SELECTED: " << result.path << '\n';

    return;
  }

  if (result.IsCancelled()) {
    std::cout << "CANCELLED\n";
    return;
  }

  std::cerr << "ERROR: " << result.error << '\n';
}

int main() {
  while (true) {
    std::cout << "\n===== Forge FileDialog Test =====\n"
              << "1. Open file\n"
              << "2. Open directory\n"
              << "3. Save file\n"
              << "4. Open project manifest\n"
              << "5. Open image\n"
              << "0. Exit\n"
              << "> ";

    std::string choice;

    if (!std::getline(std::cin, choice)) {
      break;
    }

    if (choice == "0") {
      break;
    }

    if (choice == "1") {
      PrintResult(Forge::FileDialog::OpenFile());
    } else if (choice == "2") {
      PrintResult(Forge::FileDialog::OpenDirectory());
    } else if (choice == "3") {
      PrintResult(
          Forge::FileDialog::SaveFile({{"Text files", "txt"}}, {}, "Test.txt"));
    } else if (choice == "4") {
      PrintResult(Forge::FileDialog::OpenFile({{"Levye Project", "project"}}));
    } else if (choice == "5") {
      PrintResult(Forge::FileDialog::OpenFile({{"Images", "png,jpg,jpeg"}}));
    } else {
      std::cout << "Invalid choice.\n";
    }
  }

  return 0;
}