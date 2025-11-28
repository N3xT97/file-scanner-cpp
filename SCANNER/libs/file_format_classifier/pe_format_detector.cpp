#include "pe_format_detector.h"

#include "dos_header.h"

namespace filecore {

FileFormat PeFormatDetector::GetFileFormat() const { return FileFormat::kPe32; }

bool PeFormatDetector::IsDetected(std::ifstream& file) const {
  if (!file.is_open()) return false;
  return DosHeader::Parse(file) != nullptr;
}

// PE 파일 포맷 탐지 매서드
// bool PeFormatDetector::IsDetected(std::ifstream& file) const {
//   if (!file.is_open()) return false;

//   const auto original_pos = file.tellg();
//   bool result = false;
//   do {
//     uint16_t dos_magic = 0;
//     file.read(reinterpret_cast<char*>(&dos_magic), sizeof(dos_magic));
//     if (file.gcount() != sizeof(dos_magic)) break;
//     if (dos_magic != kDosMagic) break;

//     // lfanew 위치 읽기 (0x3C)
//     file.seekg(0x3C, std::ios::beg);
//     if (!file.good()) break;

//     uint32_t lfanew = 0;
//     file.read(reinterpret_cast<char*>(&lfanew), sizeof(lfanew));
//     if (file.gcount() != sizeof(lfanew)) break;

//     // PE Signature 확인
//     file.seekg(lfanew, std::ios::beg);
//     if (!file.good()) break;

//     uint32_t pe_signature = 0;
//     file.read(reinterpret_cast<char*>(&pe_signature),
//     sizeof(pe_signature)); if (file.gcount() != sizeof(pe_signature))
//     break;

//     if (pe_signature != kPESignature) break;

//     result = true;
//   } while (false);

//   file.clear();
//   file.seekg(original_pos);
//   return result;
// }

}  // namespace filecore