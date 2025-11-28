#pragma once

#include <windows.h>

#include <fstream>
#include <memory>
#include <vector>

namespace filecore {

class SectionHeader;

using SectionHeaderPtr = std::shared_ptr<SectionHeader>;

class SectionHeader {
 public:
  SectionHeader() = delete;
  ~SectionHeader() = default;
  SectionHeader(const SectionHeader&) = delete;
  SectionHeader& operator=(const SectionHeader&) = delete;
  SectionHeader(SectionHeader&&) = default;
  SectionHeader& operator=(SectionHeader&&) = default;

  static SectionHeaderPtr Parse(std::ifstream& file, const uint32_t offset);

  std::string GetName() const;
  uint32_t GetVirtualSize() const { return section_header_.Misc.VirtualSize; }
  uint32_t GetVirtualAddress() const { return section_header_.VirtualAddress; }
  uint32_t GetSizeOfRawData() const { return section_header_.SizeOfRawData; }
  uint32_t GetPointerToRawData() const {
    return section_header_.PointerToRawData;
  }

  bool IsRvaInSection(uint32_t rva) const;
  bool IsOffsetInSection(uint32_t offset) const;

 private:
  explicit SectionHeader(const IMAGE_SECTION_HEADER& section_header)
      : section_header_(section_header) {}

  IMAGE_SECTION_HEADER section_header_;
};

}  // namespace filecore