#pragma once

#include <vector>

#include "file_format_classifier.h"

namespace filecore {

class FileFormatClassifierBuilder final {
 public:
  explicit FileFormatClassifierBuilder() = default;
  ~FileFormatClassifierBuilder() = default;
  FileFormatClassifierBuilder(const FileFormatClassifierBuilder&) = delete;
  FileFormatClassifierBuilder& operator=(const FileFormatClassifierBuilder&) =
      delete;
  FileFormatClassifierBuilder(FileFormatClassifierBuilder&&) = default;
  FileFormatClassifierBuilder& operator=(FileFormatClassifierBuilder&&) =
      default;

  FileFormatClassifierBuilder& AddDetector(IFileFormatDetectorPtr detector);
  FileFormatClassifierPtr Build();

 private:
  std::vector<IFileFormatDetectorPtr> detectors_;
};

}  // namespace filecore