#include "section_headers.h"

#include <windows.h>

#include <fstream>
#include <memory>
#include <vector>

namespace filecore {

SectionHeadersPtr SectionHeaders::Parse(std::ifstream& file,
                                        const uint32_t offset,
                                        const uint16_t number_of_sections) {
  std::streampos original_pos = file.tellg();
  file.clear();

  SectionHeadersPtr section_headers = nullptr;
  do {
    file.seekg(offset);
    if (file.fail()) break;

    std::vector<SectionHeaderPtr> sections;
    sections.reserve(number_of_sections);

    for (uint16_t i = 0; i < number_of_sections; ++i) {
      uint32_t current_offset = offset + i * sizeof(IMAGE_SECTION_HEADER);
      auto section_header = SectionHeader::Parse(file, current_offset);
      if (!section_header) break;
      sections.push_back(section_header);
    }

    if (sections.size() != number_of_sections) break;

    section_headers =
        SectionHeadersPtr(new SectionHeaders(std::move(sections)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return section_headers;
}

SectionHeaderPtr SectionHeaders::GetSectionHeader(size_t index) const {
  if (index >= section_headers_.size()) return nullptr;
  return section_headers_[index];
}

SectionHeaderPtr SectionHeaders::GetSectionHeaderContainingRva(
    uint32_t rva) const {
  for (const auto& section : section_headers_) {
    if (section->IsRvaInSection(rva)) {
      return section;
    }
  }
  return nullptr;
}

SectionHeaderPtr SectionHeaders::GetSectionHeaderContainingOffset(
    uint32_t offset) const {
  for (const auto& section : section_headers_) {
    if (section->IsOffsetInSection(offset)) {
      return section;
    }
  }
  return nullptr;
}

}  // namespace filecore
