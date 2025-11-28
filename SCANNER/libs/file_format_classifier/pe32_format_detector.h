#pragma once

#include "file_format_detector_interface.h"
#include "pe_format_detector.h"

namespace filecore {

class Pe32FormatDetector final : public IFileFormatDetector {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 생성자 선언
  explicit Pe32FormatDetector() = default;
  ~Pe32FormatDetector() override = default;
  Pe32FormatDetector(const Pe32FormatDetector&) = delete;
  Pe32FormatDetector& operator=(const Pe32FormatDetector&) = delete;
  Pe32FormatDetector(Pe32FormatDetector&&) = default;
  Pe32FormatDetector& operator=(Pe32FormatDetector&&) = default;

  FileFormat GetFileFormat() const override;

  // 파일 분류 메서드 재정의 : PE32 파일 포맷
  bool IsDetected(std::ifstream& file) const override;

 private:
  static constexpr uint16_t kPE32Magic = 0x10b;  // PE32 Magic
  PeFormatDetector pe_detector_;
};

using Pe32FormatDetectorPtr = std::shared_ptr<Pe32FormatDetector>;

}  // namespace filecore