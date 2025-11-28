#pragma once

#include <windows.h>

#include <fstream>
#include <memory>
#include <vector>

#include "data_directories.h"

namespace filecore {

class OptionalHeader32;
using OptionalHeader32Ptr = std::shared_ptr<OptionalHeader32>;

class OptionalHeader32 {
 public:
  OptionalHeader32() = delete;
  ~OptionalHeader32() = default;
  OptionalHeader32(const OptionalHeader32&) = delete;
  OptionalHeader32& operator=(const OptionalHeader32&) = delete;
  OptionalHeader32(OptionalHeader32&&) = default;
  OptionalHeader32& operator=(OptionalHeader32&&) = default;

  static OptionalHeader32Ptr Parse(std::ifstream& file, const uint32_t offset);

  uint32_t GetAddressOfEntryPoint() const {
    return optional_header_.AddressOfEntryPoint;
  }
  uint32_t GetImageBase() const { return optional_header_.ImageBase; }
  uint32_t GetNumOfRvaAndSizes() const {
    return optional_header_.NumberOfRvaAndSizes;
  }
  DataDirectoriesPtr GetDataDirectories() const { return data_directories_; }

 private:
  explicit OptionalHeader32(const IMAGE_OPTIONAL_HEADER32& optional_header,
                            DataDirectoriesPtr data_directories)
      : optional_header_(optional_header),
        data_directories_(std::move(data_directories)) {}

  IMAGE_OPTIONAL_HEADER32 optional_header_;
  DataDirectoriesPtr data_directories_;
};

}  // namespace filecore