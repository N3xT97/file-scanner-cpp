#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "file_format_classifier.h"
#include "file_sig_extractor_interface.h"

namespace filecore {

class FileSigGenerator final {
 public:
  FileSigGenerator() = delete;
  ~FileSigGenerator() = default;
  FileSigGenerator(const FileSigGenerator&) = delete;
  FileSigGenerator& operator=(const FileSigGenerator&) = delete;
  FileSigGenerator(FileSigGenerator&&) = default;
  FileSigGenerator& operator=(FileSigGenerator&&) = default;

  explicit FileSigGenerator(FileFormatClassifierPtr classifier)
      : classifier_(std::move(classifier)) {}

  IFileSigPtr Generate(std::ifstream& file_stream) const;
  void Register(IFileSigExtractorPtr extractor);
  IFileSigExtractorPtr GetExtractor(FileFormat file_format) const;

 private:
  FileFormatClassifierPtr classifier_;
  std::unordered_map<FileFormat, IFileSigExtractorPtr> extractors_;
};

using FileSigGeneratorPtr = std::shared_ptr<FileSigGenerator>;

}  // namespace filecore