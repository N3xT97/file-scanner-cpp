#pragma once

#include <windows.h>

#include <array>
#include <memory>

#include "data_directory.h"

namespace filecore {

enum class DataDirectoryIndex : uint32_t {
  kExportTable = 0,
  kImportTable = 1,
  kResourceTable = 2,
  kExceptionTable = 3,
  kCertificateTable = 4,
  kBaseRelocationTable = 5,
  kDebug = 6,
  kArchitecture = 7,
  kGlobalPtr = 8,
  kTlsTable = 9,
  kLoadConfigTable = 10,
  kBoundImport = 11,
  kIat = 12,
  kDelayImportDescriptor = 13,
  kClrRuntimeHeader = 14,
  kReserved = 15
};

class DataDirectories;
using DataDirectoriesPtr = std::shared_ptr<DataDirectories>;

class DataDirectories {
 public:
  DataDirectories() = delete;
  ~DataDirectories() = default;
  DataDirectories(const DataDirectories&) = delete;
  DataDirectories& operator=(const DataDirectories&) = delete;
  DataDirectories(DataDirectories&&) = default;
  DataDirectories& operator=(DataDirectories&&) = default;

  static DataDirectoriesPtr Parse(std::ifstream& file, const uint32_t offset,
                                  const uint32_t num_of_data_directories);

  DataDirectoryPtr GetDataDirectory(DataDirectoryIndex index) const;

 private:
  static constexpr uint32_t kNumberOfDataDirectories = 16;

  explicit DataDirectories(
      std::array<DataDirectoryPtr, kNumberOfDataDirectories> data_directories,
      uint32_t num_of_data_directories)
      : data_directories_(std::move(data_directories)),
        num_of_data_directories_(num_of_data_directories) {}

  std::array<DataDirectoryPtr, kNumberOfDataDirectories> data_directories_;
  uint32_t num_of_data_directories_;
};

}  // namespace filecore