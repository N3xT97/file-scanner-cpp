#include "file_scanner.h"

#include <windows.h>

#include <iostream>

namespace filecore {
std::vector<FileScanResultPtr> FileSigScanner::ScanDirectory(
    const std::string& dir_path) const {
  const auto search_path = dir_path + "\\*";
  WIN32_FIND_DATAA find_data;
  HANDLE hFind = FindFirstFileA(search_path.c_str(), &find_data);
  if (hFind == INVALID_HANDLE_VALUE) return {};

  std::vector<FileScanResultPtr> found_results;
  do {
    std::string name = find_data.cFileName;
    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      if (name == "." || name == "..") continue;
      auto subdir_results = ScanDirectory(dir_path + "\\" + name);
      found_results.insert(found_results.end(), subdir_results.begin(),
                           subdir_results.end());
      continue;
    }
    auto file_result = ScanFile(dir_path + "\\" + name);
    if (file_result) found_results.push_back(file_result);
  } while (FindNextFileA(hFind, &find_data) != 0);
  FindClose(hFind);
  return found_results;
}

FileScanResultPtr FileSigScanner::ScanFile(const std::string& file_path) const {
  std::ifstream file(file_path, std::ios::binary);
  if (!file) return nullptr;

  FileScanResultPtr result = nullptr;

  if (malware_classifier_) {
    try {
      std::string malware_sig = CheckMalware(file);
      if (malware_sig != "") {
        result = std::make_shared<FileScanResult>(malware_sig, file_path);
        return result;
      }
    } catch (const std::exception& e) {
      // std::cout << "[ERROR] Malware check failed for file: " << file_path
      //           << " Error: " << e.what() << "\n";
    }
  }

  std::string sig = CheckFileSig(file);
  if (!sig.empty()) {
    result = std::make_shared<FileScanResult>(sig, file_path);
  }
  return result;
}

std::string FileSigScanner::CheckMalware(std::ifstream& file) const {
  file.clear();
  file.seekg(0, std::ios::beg);
  auto malware_type = malware_classifier_->Classify(file);
  if (!malware_type) return "";
  return MalwareTypeToString(*malware_type);
}

std::string FileSigScanner::CheckFileSig(std::ifstream& file) const {
  file.clear();
  file.seekg(0, std::ios::beg);
  IFileSigPtr file_sig = file_sig_generator_->Generate(file);
  if (!file_sig) return "";
  bool is_contained = file_sig_database_->IsContained(file_sig);
  if (!is_contained) return "";
  return file_sig->ToString();
}

}  // namespace filecore