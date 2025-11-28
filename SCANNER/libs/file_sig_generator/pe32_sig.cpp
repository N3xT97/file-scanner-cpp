#include "pe32_sig.h"

#include <iomanip>
#include <sstream>

namespace filecore {

bool Pe32Sig::operator==(const IFileSig& other) const {
  const Pe32Sig* other_pe32 = dynamic_cast<const Pe32Sig*>(&other);
  if (!other_pe32) return false;
  return file_size_ == other_pe32->file_size_ &&
         file_format_ == other_pe32->file_format_ &&
         ep_rva_ == other_pe32->ep_rva_ &&
         ep_section_hash_ == other_pe32->ep_section_hash_;
}

uint64_t Pe32Sig::GetFileSize() const { return file_size_; }
FileFormat Pe32Sig::GetFileFormat() const { return file_format_; }
uint32_t Pe32Sig::GetEpRva() const { return ep_rva_; }
uint32_t Pe32Sig::GetEpSectionHash() const { return ep_section_hash_; }

std::string Pe32Sig::ToString() const {
  std::ostringstream oss;
  oss << FileFormatToString(file_format_) << "|S(" << std::setw(8)
      << std::setfill('0') << file_size_ << ")|";
  oss << "EP(" << std::hex << std::setw(8) << std::setfill('0') << ep_rva_
      << ")|";
  oss << "EPSH(" << std::hex << std::setw(8) << std::setfill('0')
      << ep_section_hash_ << ")";
  return oss.str();
}

}  // namespace filecore