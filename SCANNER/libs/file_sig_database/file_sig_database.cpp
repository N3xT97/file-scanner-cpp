#include "file_sig_database.h"

#include <windows.h>

#include <iostream>

namespace filecore {

bool FileSigDatabase::RegisterFromFile(const std::string& file_path) {
  std::ifstream file(file_path, std::ios::binary);
  if (!file) return false;

  IFileSigPtr file_sig = generator_->Generate(file);
  if (!file_sig) return false;
  // std::cout << "[GENERATED SIG] " << file_path << " > " <<
  // file_sig->ToString() << std::endl;

  uint64_t file_size = file_sig->GetFileSize();
  FileFormat file_format = file_sig->GetFileFormat();
  auto result = signatures_[file_size][file_format].insert(file_sig);
  if (!result.second) return false;
  return true;
}

bool FileSigDatabase::RegisterFromDirectory(const std::string& dir_path) {
  std::string search_path = dir_path + "\\*";
  WIN32_FIND_DATAA find_data;
  HANDLE hFind = FindFirstFileA(search_path.c_str(), &find_data);
  if (hFind == INVALID_HANDLE_VALUE) return false;
  do {
    std::string name = find_data.cFileName;
    std::string full_path = dir_path + "\\" + name;
    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      if (name == "." || name == "..") continue;
      RegisterFromDirectory(full_path);
      continue;
    }
    bool result = RegisterFromFile(full_path);
    if (!result) {
      // std::cerr << "[FAIL TO REGISTER] " << full_path << std::endl;
    }
  } while (FindNextFileA(hFind, &find_data) != 0);
  FindClose(hFind);
  return true;
}

size_t FileSigDatabase::Count() const {
  size_t count = 0;
  for (const auto& size_map : signatures_) {
    for (const auto& format_map : size_map.second) {
      count += format_map.second.size();
    }
  }
  return count;
}

bool FileSigDatabase::IsContained(IFileSigPtr file_sig) const {
  if (!file_sig) return false;

  FileFormat format = file_sig->GetFileFormat();
  uint64_t file_size = file_sig->GetFileSize();

  auto size_it = signatures_.find(file_size);
  if (size_it == signatures_.end()) return false;

  auto format_it = size_it->second.find(format);
  if (format_it == size_it->second.end()) return false;

  const auto& signatures = format_it->second;
  if (signatures.empty()) return false;

  auto find = signatures.find(file_sig);
  if (find == signatures.end()) return false;

  return true;
}

}  // namespace filecore