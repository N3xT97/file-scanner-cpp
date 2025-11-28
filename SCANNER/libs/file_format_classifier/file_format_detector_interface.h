#pragma once

#include <fstream>
#include <memory>

#include "file_format.h"

namespace filecore {

// 파일 포맷 탐지기 인터페이스
class IFileFormatDetector {
 public:
  virtual ~IFileFormatDetector() = default;

  // 파일 탐지 메서드 (순수 가상 함수)
  virtual bool IsDetected(std::ifstream& file) const = 0;

  // 탐지하는 파일 포맷 반환 메서드 (순수 가상 함수)
  virtual FileFormat GetFileFormat() const = 0;
};

using IFileFormatDetectorPtr = std::shared_ptr<IFileFormatDetector>;

}  // namespace filecore