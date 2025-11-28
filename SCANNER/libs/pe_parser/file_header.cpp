#include "file_header.h"

#include "dos_header.h"

namespace filecore {

FileHeaderPtr FileHeader::Parse(std::ifstream& file, uint32_t offset) {
  const std::streampos original_pos = file.tellg();
  file.clear();

  FileHeaderPtr file_header = nullptr;
  do {
    file.seekg(offset, std::ios::beg);
    if (file.fail()) return nullptr;

    IMAGE_FILE_HEADER file_header_data = {0};
    file.read(reinterpret_cast<char*>(&file_header_data),
              sizeof(IMAGE_FILE_HEADER));
    if (file.fail()) return nullptr;

    file_header = FileHeaderPtr(new FileHeader(file_header_data));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return file_header;
}

}  // namespace filecore
