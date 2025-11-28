#pragma once

#include <fstream>

#include "file_sig_extractor_interface.h"
#include "file_sig_interface.h"
#include "pe_header32.h"

namespace filecore {

using Pe32SigEpOffsetPtr = std::shared_ptr<uint32_t>;
using Pe32SigEpSectionHashPtr = std::shared_ptr<uint32_t>;

class Pe32SigExtractor final : public IFileSigExtractor {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 연산자 선언
  explicit Pe32SigExtractor() = default;
  ~Pe32SigExtractor() override = default;
  Pe32SigExtractor(const Pe32SigExtractor&) = delete;
  Pe32SigExtractor& operator=(const Pe32SigExtractor&) = delete;
  Pe32SigExtractor(Pe32SigExtractor&&) = default;
  Pe32SigExtractor& operator=(Pe32SigExtractor&&) = default;

  FileFormat GetFileFormat() const override;
  IFileSigPtr ExtractAll(std::ifstream& file) const override;

  Pe32SigEpOffsetPtr ExtractEpOffset(std::ifstream& file,
                                     const PeHeader32& pe_header) const;
  Pe32SigEpSectionHashPtr ExtractEpSectionHash(
      std::ifstream& file, const PeHeader32& pe_header) const;
};

}  // namespace filecore