#pragma once

#include <fstream>
#include <memory>
#include <vector>

#include "file_format.h"
#include "file_format_classifier.h"
#include "file_sig_interface.h"

namespace filecore {

class IFileSigExtractor {
 public:
  virtual ~IFileSigExtractor() = default;

  virtual IFileSigPtr ExtractAll(std::ifstream& file) const = 0;
  virtual FileFormat GetFileFormat() const = 0;

  virtual uint64_t ExtractFileSize(std::ifstream& file) const;
};

using IFileSigExtractorPtr = std::shared_ptr<IFileSigExtractor>;

}  // namespace filecore