#include "section_header.h"

namespace filecore {

SectionHeaderPtr SectionHeader::Parse(std::ifstream& file,
                                      const uint32_t offset) {
  std::streampos original_pos = file.tellg();
  file.clear();

  SectionHeaderPtr section_header = nullptr;
  do {
    file.seekg(offset);
    if (!file) return nullptr;

    IMAGE_SECTION_HEADER section_header_data = {0};
    file.read(reinterpret_cast<char*>(&section_header_data),
              sizeof(section_header_data));
    if (!file) break;

    section_header = SectionHeaderPtr(new SectionHeader(section_header_data));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return section_header;
}

std::string SectionHeader::GetName() const {
  const char* name_ptr = reinterpret_cast<const char*>(section_header_.Name);
  size_t name_length = strnlen(name_ptr, 8);
  return std::string(name_ptr, name_length);
}

bool SectionHeader::IsRvaInSection(uint32_t rva) const {
  return rva >= GetVirtualAddress() &&
         rva < GetVirtualAddress() + GetVirtualSize();
}

bool SectionHeader::IsOffsetInSection(uint32_t offset) const {
  return offset >= GetPointerToRawData() &&
         offset < GetPointerToRawData() + GetSizeOfRawData();
}

}  // namespace filecore