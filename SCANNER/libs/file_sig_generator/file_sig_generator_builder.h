#pragma once

#include <vector>

#include "file_sig_extractor_interface.h"
#include "file_sig_generator.h"

namespace filecore {

class FileSigGeneratorBuilder final {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 연산자 선언
  explicit FileSigGeneratorBuilder() = default;
  ~FileSigGeneratorBuilder() = default;
  FileSigGeneratorBuilder(const FileSigGeneratorBuilder&) = delete;
  FileSigGeneratorBuilder& operator=(const FileSigGeneratorBuilder&) = delete;
  FileSigGeneratorBuilder(FileSigGeneratorBuilder&&) = default;
  FileSigGeneratorBuilder& operator=(FileSigGeneratorBuilder&&) = default;

  // 파일 포맷 분류기 설정 메서드
  FileSigGeneratorBuilder& SetFileFormatClassifier(
      FileFormatClassifierPtr classifier);
  // 시그니처 생성기 추가 메서드
  FileSigGeneratorBuilder& AddExtractor(IFileSigExtractorPtr extractor);
  // 시그니처 생성기 빌드 메서드
  FileSigGeneratorPtr Build();

 private:
  FileFormatClassifierPtr classifier_;
  std::vector<IFileSigExtractorPtr> extractors_;
};

}  // namespace filecore