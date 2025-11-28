#include "addr_resolver.h"

namespace filecore {

uint32_t AddrResolver::RvaToOffset(const uint32_t rva) const {
  auto section_header = section_headers_->GetSectionHeaderContainingRva(rva);
  if (!section_header) return 0;

  uint32_t delta = rva - section_header->GetVirtualAddress();
  return section_header->GetPointerToRawData() + delta;
}

uint32_t AddrResolver::OffsetToRva(const uint32_t offset) const {
  auto section_header =
      section_headers_->GetSectionHeaderContainingOffset(offset);
  if (!section_header) return 0;

  uint32_t delta = offset - section_header->GetPointerToRawData();
  return section_header->GetVirtualAddress() + delta;
}
}  // namespace filecore
