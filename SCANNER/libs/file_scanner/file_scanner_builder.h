#pragma once

#include "file_scanner.h"
#include "file_sig_database.h"

namespace filecore {

class FileSigScannerBuilder final {
 public:
  explicit FileSigScannerBuilder() = default;
  ~FileSigScannerBuilder() = default;
  FileSigScannerBuilder(const FileSigScannerBuilder&) = delete;
  FileSigScannerBuilder& operator=(const FileSigScannerBuilder&) = delete;
  FileSigScannerBuilder(FileSigScannerBuilder&&) = default;
  FileSigScannerBuilder& operator=(FileSigScannerBuilder&&) = default;

  FileSigScannerBuilder& SetMalwareClassifier(
      MalwareClassifierPtr malware_classifier);
  FileSigScannerBuilder& SetFileSigDatabase(
      FileSigDatabasePtr file_sig_database);
  FileSigScannerBuilder& SetFileSigGenerator(
      FileSigGeneratorPtr file_sig_generator);
  FileSigScannerPtr Build();

 private:
  MalwareClassifierPtr malware_classifier_;
  FileSigGeneratorPtr file_sig_generator_;
  FileSigDatabasePtr file_sig_database_;
};

using FileSigScannerBuilderPtr = std::shared_ptr<FileSigScannerBuilder>;

}  // namespace filecore