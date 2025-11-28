#include "optional_header32.h"

namespace filecore {

OptionalHeader32Ptr OptionalHeader32::Parse(std::ifstream& file,
                                            uint32_t offset) {
  std::streampos original_pos = file.tellg();
  file.clear();

  OptionalHeader32Ptr optional_header = nullptr;
  do {
    file.seekg(offset, std::ios::beg);
    if (file.fail()) return nullptr;

    IMAGE_OPTIONAL_HEADER32 optional_header32_data = {0};
    file.read(reinterpret_cast<char*>(&optional_header32_data),
              sizeof(IMAGE_OPTIONAL_HEADER32));
    if (file.fail()) return nullptr;

    if (optional_header32_data.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC)
      return nullptr;

    uint32_t data_directories_offset =
        offset + offsetof(IMAGE_OPTIONAL_HEADER32, DataDirectory);
    DataDirectoriesPtr data_directories =
        DataDirectories::Parse(file, data_directories_offset,
                               optional_header32_data.NumberOfRvaAndSizes);
    if (!data_directories) return nullptr;

    optional_header = OptionalHeader32Ptr(new OptionalHeader32(
        optional_header32_data, std::move(data_directories)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return optional_header;
}

}  // namespace filecore