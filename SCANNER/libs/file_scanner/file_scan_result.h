#pragma once

#include <memory>
#include <string>

#include "file_sig_interface.h"

namespace filecore {

class FileScanResult {
 public:
  FileScanResult() = delete;
  ~FileScanResult() = default;
  FileScanResult(const FileScanResult&) = delete;
  FileScanResult& operator=(const FileScanResult&) = delete;
  FileScanResult(FileScanResult&&) = default;
  FileScanResult& operator=(FileScanResult&&) = default;

  explicit FileScanResult(const std::string& file_sig,
                          const std::string& file_path)
      : file_sig_(file_sig), file_path_(file_path) {}

  std::string GetSignature() const { return file_sig_; }
  std::string GetFilePath() const { return file_path_; }

 private:
  std::string file_sig_ = "";
  std::string file_path_ = "";
};

using FileScanResultPtr = std::shared_ptr<FileScanResult>;

}  // namespace filecore