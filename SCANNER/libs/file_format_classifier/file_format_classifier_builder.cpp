#include "file_format_classifier_builder.h"

namespace filecore {

FileFormatClassifierBuilder& FileFormatClassifierBuilder::AddDetector(
    IFileFormatDetectorPtr detector) {
  detectors_.emplace_back(std::move(detector));
  return *this;
}

FileFormatClassifierPtr FileFormatClassifierBuilder::Build() {
  FileFormatClassifierPtr classifier = std::make_shared<FileFormatClassifier>();
  for (const auto& detector : detectors_) {
    classifier->Register(detector);
  }
  return classifier;
}

}  // namespace filecore
