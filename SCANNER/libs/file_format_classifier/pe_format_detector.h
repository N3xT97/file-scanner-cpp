#pragma once

#include "file_format_detector_interface.h"

namespace filecore {

class PeFormatDetector final : public IFileFormatDetector {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 연산자 선언
  explicit PeFormatDetector() = default;
  ~PeFormatDetector() override = default;
  PeFormatDetector(const PeFormatDetector&) = delete;
  PeFormatDetector& operator=(const PeFormatDetector&) = delete;
  PeFormatDetector(PeFormatDetector&&) = default;
  PeFormatDetector& operator=(PeFormatDetector&&) = default;

  // 탐지하는 파일 포맷 반환 메서드
  FileFormat GetFileFormat() const override;

  // 파일 탐지 메서드 재정의 : PE 포맷
  bool IsDetected(std::ifstream& file) const override;

 private:
  static constexpr uint16_t kDosMagic = 0x5A4D;         // Dos Magic 'MZ'
  static constexpr uint32_t kPESignature = 0x00004550;  // PE Signature "PE\0\0"
};

using PeFormatDetectorPtr = std::shared_ptr<PeFormatDetector>;

}  // namespace filecore