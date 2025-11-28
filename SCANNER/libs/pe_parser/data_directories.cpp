#include "data_directories.h"

namespace filecore {

DataDirectoriesPtr DataDirectories::Parse(
    std::ifstream& file, const uint32_t offset,
    const uint32_t num_of_data_directories) {
  std::streampos original_pos = file.tellg();
  file.clear();

  DataDirectoriesPtr result = nullptr;
  do {
    if (num_of_data_directories > kNumberOfDataDirectories) break;

    file.seekg(offset, std::ios::beg);
    if (!file) return nullptr;

    std::array<DataDirectoryPtr, kNumberOfDataDirectories> data_directories;
    for (uint32_t i = 0; i < num_of_data_directories; ++i) {
      DataDirectoryPtr dir =
          DataDirectory::Parse(file, offset + i * sizeof(IMAGE_DATA_DIRECTORY));
      if (!dir) return nullptr;
      data_directories[i] = std::move(dir);
    }

    result = DataDirectoriesPtr(new DataDirectories(std::move(data_directories),
                                                    num_of_data_directories));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return result;
}

DataDirectoryPtr DataDirectories::GetDataDirectory(
    DataDirectoryIndex index) const {
  size_t idx = static_cast<size_t>(index);
  if (idx >= num_of_data_directories_) return nullptr;
  return data_directories_[idx];
}

}  // namespace filecore