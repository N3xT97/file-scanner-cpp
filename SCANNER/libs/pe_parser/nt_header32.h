#pragma once

#include "file_header.h"
#include "optional_header32.h"

namespace filecore {

class NtHeader32;
using NtHeader32Ptr = std::shared_ptr<NtHeader32>;

class NtHeader32 {
 public:
  NtHeader32() = delete;
  ~NtHeader32() = default;
  NtHeader32(const NtHeader32&) = delete;
  NtHeader32& operator=(const NtHeader32&) = delete;
  NtHeader32(NtHeader32&&) = default;
  NtHeader32& operator=(NtHeader32&&) = default;

  static NtHeader32Ptr Parse(std::ifstream& file, const uint32_t offset);

  uint32_t GetSignature() const { return signature_; }
  const FileHeaderPtr& GetFileHeader() const { return file_header_; }
  const OptionalHeader32Ptr& GetOptionalHeader() const {
    return optional_header_;
  }

 private:
  explicit NtHeader32(const uint32_t signature, const FileHeaderPtr file_header,
                      const OptionalHeader32Ptr optional_header)
      : signature_(signature),
        file_header_(std::move(file_header)),
        optional_header_(std::move(optional_header)) {}

  uint32_t signature_;
  FileHeaderPtr file_header_;
  OptionalHeader32Ptr optional_header_;
};

}  // namespace filecore