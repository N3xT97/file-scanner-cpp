#include "pe32_sig_extractor.h"

#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

#include "pe32_sig.h"

namespace filecore {

FileFormat Pe32SigExtractor::GetFileFormat() const { return FileFormat::kPe32; }

IFileSigPtr Pe32SigExtractor::ExtractAll(std::ifstream& file) const {
  std::streampos original_pos = file.tellg();
  file.clear();

  IFileSigPtr file_sig = nullptr;
  do {
    PeHeader32Ptr pe_header = PeHeader32::Parse(file);
    if (!pe_header) break;

    Pe32SigEpOffsetPtr entry_point = ExtractEpOffset(file, *pe_header);
    if (!entry_point) break;

    Pe32SigEpSectionHashPtr ep_section_hash =
        ExtractEpSectionHash(file, *pe_header);
    if (!ep_section_hash) break;

    uint64_t file_size = ExtractFileSize(file);
    FileFormat format = GetFileFormat();

    file_sig = Pe32SigPtr(new Pe32Sig(file_size, format, *entry_point,
                                      static_cast<uint32_t>(*ep_section_hash)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return file_sig;
}

Pe32SigEpOffsetPtr Pe32SigExtractor::ExtractEpOffset(
    std::ifstream& file, const PeHeader32& pe_header) const {
  std::streampos original_pos = file.tellg();
  file.clear();

  Pe32SigEpOffsetPtr result = nullptr;
  do {
    uint32_t ep_rva =
        pe_header.GetNtHeader()->GetOptionalHeader()->GetAddressOfEntryPoint();
    uint32_t ep_offset = pe_header.RvaToOffset(ep_rva);
    result = std::make_shared<uint32_t>(ep_offset);
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return result;
}

Pe32SigEpSectionHashPtr Pe32SigExtractor::ExtractEpSectionHash(
    std::ifstream& file, const PeHeader32& pe_header) const {
  std::streampos original_pos = file.tellg();
  file.clear();

  Pe32SigEpSectionHashPtr ep_section_hash = nullptr;
  do {
    uint32_t entry_rva =
        pe_header.GetOptionalHeader()->GetAddressOfEntryPoint();

    uint32_t ep_offset = pe_header.RvaToOffset(entry_rva);
    if (ep_offset == 0) break;

    file.seekg(ep_offset, std::ios::beg);
    if (!file) break;

    uint64_t file_size = ExtractFileSize(file);
    size_t extract_size =
        static_cast<size_t>(std::min<uint64_t>(0x1000, file_size - ep_offset));

    std::vector<char> buf(extract_size);
    file.read(buf.data(), buf.size());
    if (file.bad()) break;

    buf.resize(static_cast<size_t>(file.gcount()));

    // 해시 계산 (FNV-1a)
    uint32_t hash = 2166136261u;
    for (unsigned char c : buf) {
      hash ^= c;
      hash *= 16777619u;
    }

    ep_section_hash = std::make_shared<uint32_t>(hash);
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return ep_section_hash;
}

}  // namespace filecore