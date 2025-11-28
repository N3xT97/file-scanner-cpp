#include "data_directory.h"

namespace filecore {

DataDirectoryPtr filecore::DataDirectory::Parse(std::ifstream& file,
                                                const uint32_t offset) {
  std::streampos original_pos = file.tellg();
  file.clear();

  DataDirectoryPtr result = nullptr;
  do {
    file.seekg(offset);
    if (!file) break;

    IMAGE_DATA_DIRECTORY data_directory = {0};
    file.read(reinterpret_cast<char*>(&data_directory), sizeof(data_directory));
    if (!file) break;

    result = DataDirectoryPtr(new DataDirectory(data_directory));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return result;
}

}  // namespace filecore