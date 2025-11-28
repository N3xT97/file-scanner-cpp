#pragma once

#include <windows.h>

#include <fstream>
#include <memory>

#include "addr_resolver.h"
#include "dos_header.h"
#include "import_directories.h"
#include "nt_header32.h"
#include "section_headers.h"

namespace filecore {

class PeHeader32;
using PeHeader32Ptr = std::shared_ptr<PeHeader32>;

class PeHeader32 {
 public:
  PeHeader32() = delete;
  ~PeHeader32() = default;
  PeHeader32(const PeHeader32&) = delete;
  PeHeader32& operator=(const PeHeader32&) = delete;
  PeHeader32(PeHeader32&&) = default;
  PeHeader32& operator=(PeHeader32&&) = default;

  static PeHeader32Ptr Parse(std::ifstream& file);
  static bool IsPe32(std::ifstream& file);

  DosHeaderPtr GetDosHeader() const { return dos_header_; }
  NtHeader32Ptr GetNtHeader() const { return nt_header_; }
  FileHeaderPtr GetFileHeader() const { return nt_header_->GetFileHeader(); }
  OptionalHeader32Ptr GetOptionalHeader() const {
    return nt_header_->GetOptionalHeader();
  }
  SectionHeadersPtr GetSectionHeaders() const { return section_headers_; }
  AddrResolverPtr GetAddrResolver() const { return addr_resolver_; }

  ImportDirectoriesPtr GetImportDirectories() const {
    return import_directories_;
  }

  uint32_t RvaToOffset(uint32_t rva) const {
    return addr_resolver_->RvaToOffset(rva);
  }
  uint32_t OffsetToRva(uint32_t offset) const {
    return addr_resolver_->OffsetToRva(offset);
  }

 private:
  explicit PeHeader32(DosHeaderPtr dos_header, NtHeader32Ptr nt_header,
                      SectionHeadersPtr section_headers,
                      AddrResolverPtr addr_resolver,
                      ImportDirectoriesPtr import_directories)
      : dos_header_(std::move(dos_header)),
        nt_header_(std::move(nt_header)),
        section_headers_(std::move(section_headers)),
        addr_resolver_(std::move(addr_resolver)),
        import_directories_(std::move(import_directories)) {}

  DosHeaderPtr dos_header_;
  NtHeader32Ptr nt_header_;
  SectionHeadersPtr section_headers_;

  AddrResolverPtr addr_resolver_;

  ImportDirectoriesPtr import_directories_;
};

}  // namespace filecore