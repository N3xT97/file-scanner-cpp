#include "nt_header32.h"

namespace filecore {

NtHeader32Ptr filecore::NtHeader32::Parse(std::ifstream& file,
                                          uint32_t offset) {
  const std::streampos original_pos = file.tellg();
  file.clear();

  NtHeader32Ptr nt_header = nullptr;
  do {
    file.seekg(offset, std::ios::beg);
    if (file.fail()) return nullptr;

    uint32_t signature = 0;
    file.read(reinterpret_cast<char*>(&signature), sizeof(signature));
    if (file.fail()) return nullptr;

    if (signature != IMAGE_NT_SIGNATURE) return nullptr;

    uint32_t file_header_offset = offset + 4;
    const auto file_header = FileHeader::Parse(file, file_header_offset);
    if (!file_header) return nullptr;

    uint32_t optional_header_offset =
        file_header_offset + sizeof(IMAGE_FILE_HEADER);
    const auto optional_header =
        OptionalHeader32::Parse(file, optional_header_offset);
    if (!optional_header) return nullptr;

    nt_header =
        NtHeader32Ptr(new NtHeader32(signature, file_header, optional_header));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return nt_header;
}

}  // namespace filecore