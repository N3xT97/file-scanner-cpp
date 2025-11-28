#include "file_format_classifier.h"

#include <algorithm>
#include <vector>

namespace filecore {

// 등록된 탐지기를 추가하는 메서드
void FileFormatClassifier::Register(IFileFormatDetectorPtr detector) {
  classifiers_.emplace(detector->GetFileFormat(), std::move(detector));
}

IFileFormatDetectorPtr FileFormatClassifier::GetDetector(
    FileFormat format) const {
  const auto find = classifiers_.find(format);
  if (find == classifiers_.end()) return nullptr;
  IFileFormatDetectorPtr detector = find->second;
  return detector;
}

// 파일 포맷을 분류하는 메서드
FileFormatPtr FileFormatClassifier::Classify(std::ifstream& file) const {
  if (!file.is_open()) return nullptr;

  std::streampos original_pos = file.tellg();

  std::vector<FileFormat> formats;
  for (const auto& pair : classifiers_) {
    file.clear();
    file.seekg(original_pos);

    const FileFormat format = pair.first;
    const IFileFormatDetectorPtr& detector = pair.second;

    bool match = detector->IsDetected(file);
    if (match) formats.push_back(format);
  }
  file.clear();
  file.seekg(original_pos);

  const size_t num_formats = formats.size();
  if (num_formats == 0) {
    return std::make_shared<FileFormat>(FileFormat::kUnknown);
  }

  if (num_formats == 1) {
    return std::make_shared<FileFormat>(formats[0]);
  }

  FileFormat major_format = *std::max_element(formats.begin(), formats.end());
  return std::make_shared<FileFormat>(major_format);
}

}  // namespace filecore