#pragma once

#include <windows.h>

#include <fstream>
#include <memory>

namespace filecore {

class FileHeader;
using FileHeaderPtr = std::shared_ptr<FileHeader>;

class FileHeader {
 public:
  FileHeader() = delete;
  ~FileHeader() = default;
  FileHeader(const FileHeader&) = delete;
  FileHeader& operator=(const FileHeader&) = delete;
  FileHeader(FileHeader&&) = default;
  FileHeader& operator=(FileHeader&&) = default;

  static FileHeaderPtr Parse(std::ifstream& file, const uint32_t offset);

  uint16_t GetNumberOfSections() const { return file_header_.NumberOfSections; }
  uint32_t GetSizeOfOptionalHeader() const {
    return file_header_.SizeOfOptionalHeader;
  }
  uint16_t GetCharacteristics() const { return file_header_.Characteristics; }

 private:
  explicit FileHeader(const IMAGE_FILE_HEADER& file_header)
      : file_header_(file_header) {}

  IMAGE_FILE_HEADER file_header_;
};

}  // namespace filecore