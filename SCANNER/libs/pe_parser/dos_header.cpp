#include "dos_header.h"

namespace filecore {

DosHeaderPtr DosHeader::Parse(std::ifstream& file) {
  const std::streampos original_pos = file.tellg();
  file.clear();

  DosHeaderPtr dos_header = nullptr;
  do {
    IMAGE_DOS_HEADER dos_header_data = {0};
    file.read(reinterpret_cast<char*>(&dos_header_data),
              sizeof(IMAGE_DOS_HEADER));
    if (file.fail()) return nullptr;
    if (dos_header_data.e_magic != IMAGE_DOS_SIGNATURE) return nullptr;

    dos_header = DosHeaderPtr(new DosHeader(dos_header_data));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return dos_header;
}

}  // namespace filecore