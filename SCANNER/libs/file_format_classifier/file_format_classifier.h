#pragma once

#include <unordered_map>

#include "file_format.h"
#include "file_format_detector_interface.h"

namespace filecore {

class FileFormatClassifier final {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 연산자 선언
  explicit FileFormatClassifier() = default;
  ~FileFormatClassifier() = default;
  FileFormatClassifier(const FileFormatClassifier&) = delete;
  FileFormatClassifier& operator=(const FileFormatClassifier&) = delete;
  FileFormatClassifier(FileFormatClassifier&&) = default;
  FileFormatClassifier& operator=(FileFormatClassifier&&) = default;

  // 등록된 탐지기를 추가하는 메서드
  void Register(IFileFormatDetectorPtr detector);
  // 파일 포맷 탐지기 반환 메서드
  IFileFormatDetectorPtr GetDetector(FileFormat format) const;
  // 파일 포맷을 분류하는 메서드
  FileFormatPtr Classify(std::ifstream& file) const;

 private:
  std::unordered_map<FileFormat, IFileFormatDetectorPtr> classifiers_;
};

using FileFormatClassifierPtr = std::shared_ptr<FileFormatClassifier>;

}  // namespace filecore