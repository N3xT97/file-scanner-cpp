#pragma once

#include <windows.h>

#include <fstream>
#include <memory>
#include <vector>

#include "import_directory.h"

namespace filecore {

class ImportDirectories;
using ImportDirectoriesPtr = std::shared_ptr<ImportDirectories>;

class ImportDirectories {
 public:
  ImportDirectories() = delete;
  ~ImportDirectories() = default;
  ImportDirectories(const ImportDirectories&) = delete;
  ImportDirectories& operator=(const ImportDirectories&) = delete;
  ImportDirectories(ImportDirectories&&) = default;
  ImportDirectories& operator=(ImportDirectories&&) = default;

  static ImportDirectoriesPtr Parse(std::ifstream& file, uint32_t offset,
                                    const AddrResolver& addr_resolver);

  size_t Size() const { return import_directories_.size(); }
  const ImportDirectoryPtr* GetImportDirectory(size_t index) const;
  const ImportDirectoryPtr* GetImportDirectoryByName(
      const std::string& dll_name) const;

 private:
  explicit ImportDirectories(std::vector<ImportDirectoryPtr>&& directories)
      : import_directories_(std::move(directories)) {}

  std::vector<ImportDirectoryPtr> import_directories_;
};

}  // namespace filecore
