#include "file_sig_generator_builder.h"

namespace filecore {

FileSigGeneratorBuilder& FileSigGeneratorBuilder::SetFileFormatClassifier(
    FileFormatClassifierPtr classifier) {
  classifier_ = std::move(classifier);
  return *this;
}

FileSigGeneratorBuilder& FileSigGeneratorBuilder::AddExtractor(
    IFileSigExtractorPtr extractor) {
  extractors_.push_back(std::move(extractor));
  return *this;
}

FileSigGeneratorPtr FileSigGeneratorBuilder::Build() {
  if (!classifier_) return nullptr;
  FileSigGeneratorPtr generator =
      std::make_shared<FileSigGenerator>(classifier_);
  for (const auto& extractor : extractors_) {
    generator->Register(extractor);
  }
  return generator;
}

}  // namespace filecore