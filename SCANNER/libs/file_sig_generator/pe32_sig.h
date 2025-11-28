#pragma once

#include "file_format.h"
#include "file_sig_interface.h"

namespace filecore {

class Pe32Sig final : public IFileSig {
 public:
  // 기본 생성자, 소멸자, 복사 및 이동 연산자 선언
  Pe32Sig() = delete;
  ~Pe32Sig() override = default;
  Pe32Sig(const Pe32Sig&) = delete;
  Pe32Sig& operator=(const Pe32Sig&) = delete;
  Pe32Sig(Pe32Sig&&) = default;
  Pe32Sig& operator=(Pe32Sig&&) = default;

  explicit Pe32Sig(uint64_t file_size, FileFormat file_format, uint32_t ep_rva,
                   uint32_t ep_section_hash)
      : file_size_(file_size),
        file_format_(file_format),
        ep_rva_(ep_rva),
        ep_section_hash_(ep_section_hash) {}

  uint64_t GetFileSize() const override;
  FileFormat GetFileFormat() const override;
  std::string ToString() const override;

  bool operator==(const IFileSig& other) const override;

  uint32_t GetEpRva() const;
  uint32_t GetEpSectionHash() const;

 private:
  uint64_t file_size_;
  FileFormat file_format_;
  uint32_t ep_rva_;
  uint32_t ep_section_hash_;
};

using Pe32SigPtr = std::shared_ptr<Pe32Sig>;

}  // namespace filecore