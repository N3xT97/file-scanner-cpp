#include "pe32_format_detector.h"

#include "pe_header32.h"

namespace filecore {

FileFormat Pe32FormatDetector::GetFileFormat() const {
  return FileFormat::kPe32;
}

// PE32 파일 포맷 분류 매서드
bool Pe32FormatDetector::IsDetected(std::ifstream& file) const {
  std::streampos original_pos = file.tellg();
  file.clear();

  bool result = PeHeader32::IsPe32(file);

  file.seekg(original_pos);
  file.clear();
  return result;
}

}  // namespace filecore