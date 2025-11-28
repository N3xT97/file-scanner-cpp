#pragma once

#include <windows.h>

#include <fstream>
#include <memory>
#include <vector>

#include "section_header.h"

namespace filecore {

class SectionHeaders;

using SectionHeadersPtr = std::shared_ptr<SectionHeaders>;

class SectionHeaders {
 public:
  SectionHeaders() = delete;
  ~SectionHeaders() = default;
  SectionHeaders(const SectionHeaders&) = delete;
  SectionHeaders& operator=(const SectionHeaders&) = delete;
  SectionHeaders(SectionHeaders&&) = default;
  SectionHeaders& operator=(SectionHeaders&&) = default;

  static SectionHeadersPtr Parse(std::ifstream& file, const uint32_t offset,
                                 const uint16_t number_of_sections);

  size_t Size() const { return section_headers_.size(); }
  SectionHeaderPtr GetSectionHeader(size_t index) const;
  SectionHeaderPtr GetSectionHeaderContainingRva(uint32_t rva) const;
  SectionHeaderPtr GetSectionHeaderContainingOffset(uint32_t offset) const;

 private:
  explicit SectionHeaders(const std::vector<SectionHeaderPtr>& section_headers)
      : section_headers_(section_headers) {}

  std::vector<SectionHeaderPtr> section_headers_;
};

}  // namespace filecore