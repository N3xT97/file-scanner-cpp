#include "file_sig_extractor_interface.h"

namespace filecore {

uint64_t IFileSigExtractor::ExtractFileSize(std::ifstream& file) const {
  if (!file.is_open()) return 0;

  file.clear();
  file.seekg(0, std::ios::end);
  std::streamoff fsize = file.tellg();
  file.seekg(0, std::ios::beg);

  if (fsize < 0) return 0;
  return static_cast<uint64_t>(fsize);
}

}  // namespace filecore
