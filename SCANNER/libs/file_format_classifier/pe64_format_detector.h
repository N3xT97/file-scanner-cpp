#pragma once

#include "file_format_detector_interface.h"
#include "pe_format_detector.h"

namespace filecore {

class Pe64FormatDetector final : public IFileFormatDetector {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 생성자 선언
  explicit Pe64FormatDetector() = default;
  ~Pe64FormatDetector() override = default;
  Pe64FormatDetector(const Pe64FormatDetector&) = delete;
  Pe64FormatDetector& operator=(const Pe64FormatDetector&) = delete;
  Pe64FormatDetector(Pe64FormatDetector&&) = default;
  Pe64FormatDetector& operator=(Pe64FormatDetector&&) = default;

  FileFormat GetFileFormat() const override;

  // 파일 분류 메서드 재정의 : PE64 파일 포맷
  bool IsDetected(std::ifstream& file) const override;

 private:
  static constexpr uint16_t kPE64Magic = 0x20b;  // PE64 Magic
  PeFormatDetector pe_detector_;
};

using Pe64FormatDetectorPtr = std::shared_ptr<Pe64FormatDetector>;

}  // namespace filecore