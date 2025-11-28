#pragma once

#include <windows.h>

#include <fstream>
#include <memory>

namespace filecore {

enum DirectoryType {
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

class DataDirectory;
using DataDirectoryPtr = std::shared_ptr<DataDirectory>;

class DataDirectory {
 public:
  DataDirectory() = delete;
  ~DataDirectory() = default;
  DataDirectory(const DataDirectory&) = delete;
  DataDirectory& operator=(const DataDirectory&) = delete;
  DataDirectory(DataDirectory&&) = default;
  DataDirectory& operator=(DataDirectory&&) = default;

  static DataDirectoryPtr Parse(std::ifstream& file, const uint32_t offset);

  uint32_t GetRva() const { return data_directory_.VirtualAddress; }
  uint32_t GetSize() const { return data_directory_.Size; }

 private:
  explicit DataDirectory(const IMAGE_DATA_DIRECTORY& data_directory)
      : data_directory_(data_directory) {}

  IMAGE_DATA_DIRECTORY data_directory_;
};

}  // namespace filecore
