#pragma once

#include <memory>

namespace filecore {

// 파일 포맷 열거형
enum class FileFormat {
  kPe32,
  kPe64,
  kUnknown,
};

using FileFormatPtr = std::shared_ptr<FileFormat>;

const char* FileFormatToString(FileFormat format);

}  // namespace filecore