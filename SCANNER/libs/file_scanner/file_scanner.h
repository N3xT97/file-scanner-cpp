#pragma once

#include "file_scan_result.h"
#include "file_sig_database.h"
#include "file_sig_generator.h"
#include "malware_classifier.h"

namespace filecore {

class FileSigScanner {
 public:
  FileSigScanner() = delete;
  ~FileSigScanner() = default;
  FileSigScanner(const FileSigScanner&) = delete;
  FileSigScanner& operator=(const FileSigScanner&) = delete;
  FileSigScanner(FileSigScanner&&) = default;
  FileSigScanner& operator=(FileSigScanner&&) = default;

  explicit FileSigScanner(MalwareClassifierPtr malware_classifier,
                          FileSigGeneratorPtr file_sig_generator,
                          FileSigDatabasePtr file_sig_database)
      : malware_classifier_(std::move(malware_classifier)),
        file_sig_generator_(std::move(file_sig_generator)),
        file_sig_database_(std::move(file_sig_database)) {}

  FileScanResultPtr ScanFile(const std::string& file_path) const;
  std::vector<FileScanResultPtr> ScanDirectory(
      const std::string& dir_path) const;

 private:
  MalwareClassifierPtr malware_classifier_;
  FileSigGeneratorPtr file_sig_generator_;
  FileSigDatabasePtr file_sig_database_;

  std::string CheckMalware(std::ifstream& file) const;
  std::string CheckFileSig(std::ifstream& file) const;
};

using FileSigScannerPtr = std::shared_ptr<FileSigScanner>;

}  // namespace filecore