#pragma once

#include "section_headers.h"

namespace filecore {

class AddrResolver;
using AddrResolverPtr = std::shared_ptr<AddrResolver>;

class AddrResolver {
 public:
  AddrResolver() = delete;
  ~AddrResolver() = default;
  AddrResolver(const AddrResolver&) = delete;
  AddrResolver& operator=(const AddrResolver&) = delete;
  AddrResolver(AddrResolver&&) = default;
  AddrResolver& operator=(AddrResolver&&) = default;

  explicit AddrResolver(SectionHeadersPtr section_headers)
      : section_headers_(std::move(section_headers)) {}

  uint32_t RvaToOffset(const uint32_t rva) const;
  uint32_t OffsetToRva(const uint32_t offset) const;

 public:
  SectionHeadersPtr section_headers_;
};

}  // namespace filecore