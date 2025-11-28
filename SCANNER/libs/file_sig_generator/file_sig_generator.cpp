#include "file_sig_generator.h"

#include <iostream>

namespace filecore {

IFileSigExtractorPtr FileSigGenerator::GetExtractor(
    FileFormat file_format) const {
  auto find = extractors_.find(file_format);
  if (find == extractors_.end()) return nullptr;
  IFileSigExtractorPtr extractor = find->second;
  return extractor;
}

IFileSigPtr FileSigGenerator::Generate(std::ifstream& file) const {
  if (!file.is_open() || file.bad()) return nullptr;

  FileFormatPtr format = classifier_->Classify(file);
  if (!format) return nullptr;

  IFileSigExtractorPtr extractor = GetExtractor(*format);
  if (!extractor) return nullptr;

  IFileSigPtr signature = extractor->ExtractAll(file);
  return signature;
}

void FileSigGenerator::Register(IFileSigExtractorPtr extractor) {
  extractors_.emplace(extractor->GetFileFormat(), std::move(extractor));
}

}  // namespace filecore