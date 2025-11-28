#include "pe64_format_detector.h"

namespace filecore {

FileFormat Pe64FormatDetector::GetFileFormat() const {
  return FileFormat::kPe64;
}

// PE64 파일 포맷 분류 매서드
bool Pe64FormatDetector::IsDetected(std::ifstream& file) const {
  if (!file.is_open()) return false;

  const std::streampos original_pos = file.tellg();

  bool result = false;
  do {
    // 항상 파일 시작부터 분석 시작
    file.seekg(0x0, std::ios::beg);
    if (!file.good()) break;

    // 먼저 PE 포맷인지 확인
    if (!pe_detector_.IsDetected(file)) break;

    // lfanew 위치 읽기 (0x3C)
    file.seekg(0x3C, std::ios::beg);
    if (!file.good()) break;

    uint32_t lfanew = 0;
    file.read(reinterpret_cast<char*>(&lfanew), sizeof(lfanew));
    if (file.gcount() != sizeof(lfanew)) break;

    // Optional Header Magic 확인 (NT Header + PE Signature(4) + COFF
    // Header(20))
    file.seekg(lfanew + 4 + 20, std::ios::beg);
    if (!file.good()) break;

    uint16_t magic = 0;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    if (file.gcount() != sizeof(magic)) break;
    if (magic != kPE64Magic) break;

    result = true;
  } while (false);

  file.clear();
  file.seekg(original_pos);
  return result;
}

}  // namespace filecore