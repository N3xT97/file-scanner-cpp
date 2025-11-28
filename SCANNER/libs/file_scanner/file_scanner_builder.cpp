#include "file_scanner_builder.h"

#include <iostream>

namespace filecore {

FileSigScannerBuilder& FileSigScannerBuilder::SetMalwareClassifier(
    MalwareClassifierPtr malware_classifier) {
  malware_classifier_ = malware_classifier;
  return *this;
}

FileSigScannerBuilder& FileSigScannerBuilder::SetFileSigDatabase(
    FileSigDatabasePtr file_sig_database) {
  file_sig_database_ = file_sig_database;
  return *this;
}

FileSigScannerBuilder& FileSigScannerBuilder::SetFileSigGenerator(
    FileSigGeneratorPtr file_sig_generator) {
  file_sig_generator_ = file_sig_generator;
  return *this;
}

FileSigScannerPtr FileSigScannerBuilder::Build() {
  if (!malware_classifier_) {
    std::cout << "[INFO] Malware Classifier가 설정되지 않았습니다.\n";
  }
  if (!file_sig_generator_) {
    std::cout << "[INFO] File Signature Generator가 설정되지 않았습니다.\n";
  }
  if (!file_sig_database_) {
    std::cout << "[INFO] File Signature Database가 설정되지 않았습니다.\n";
  }

  return std::make_shared<FileSigScanner>(
      malware_classifier_, file_sig_generator_, file_sig_database_);
}

}  // namespace filecore