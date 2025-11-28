#pragma once

#include <windows.h>

#include <fstream>
#include <memory>

namespace filecore {

class DosHeader;
using DosHeaderPtr = std::shared_ptr<DosHeader>;

class DosHeader {
 public:
  DosHeader() = delete;
  ~DosHeader() = default;
  DosHeader(const DosHeader&) = delete;
  DosHeader& operator=(const DosHeader&) = delete;
  DosHeader(DosHeader&&) = default;
  DosHeader& operator=(DosHeader&&) = default;

  static DosHeaderPtr Parse(std::ifstream& file);

  uint16_t GetMagic() const { return dos_header_.e_magic; }
  uint32_t GetLfanew() const { return dos_header_.e_lfanew; }

 private:
  explicit DosHeader(const IMAGE_DOS_HEADER& dos_header)
      : dos_header_(dos_header) {}
  IMAGE_DOS_HEADER dos_header_;
};

}  // namespace filecore