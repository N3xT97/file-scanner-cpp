#include "import_directories.h"

namespace filecore {

ImportDirectoriesPtr ImportDirectories::Parse(
    std::ifstream& file, uint32_t offset, const AddrResolver& addr_resolver) {
  std::streampos original_pos = file.tellg();
  file.clear();

  ImportDirectoriesPtr result = nullptr;
  do {
    std::vector<ImportDirectoryPtr> directories;

    uint32_t current_offset = offset;
    while (true) {
      // NULL 디스크립터 체크 (배열의 끝)
      file.seekg(current_offset);
      if (!file) break;

      IMAGE_IMPORT_DESCRIPTOR temp;
      file.read(reinterpret_cast<char*>(&temp), sizeof(temp));
      if (!file) break;

      // IMAGE_IMPORT_DESCRIPTOR의 모든 필드가 0이면 종료
      if (temp.OriginalFirstThunk == 0 && temp.TimeDateStamp == 0 &&
          temp.ForwarderChain == 0 && temp.Name == 0 && temp.FirstThunk == 0) {
        break;  // NULL descriptor found - end of array
      }

      // ImportDirectory 파싱
      auto directory =
          ImportDirectory::Parse(file, current_offset, addr_resolver);
      if (!directory) break;

      directories.push_back(std::move(directory));
      current_offset += sizeof(IMAGE_IMPORT_DESCRIPTOR);
    }

    if (directories.empty()) break;

    result =
        ImportDirectoriesPtr(new ImportDirectories(std::move(directories)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return result;
}

const ImportDirectoryPtr* ImportDirectories::GetImportDirectory(
    size_t index) const {
  if (index >= Size()) return nullptr;
  return &import_directories_[index];
}

const ImportDirectoryPtr* ImportDirectories::GetImportDirectoryByName(
    const std::string& dll_name) const {
  for (const auto& dir : import_directories_) {
    if (dir->GetDllName() == dll_name) {
      return &dir;
    }
  }
  return nullptr;
}

}  // namespace filecore
