#pragma once

#include <memory>
#include <string>

#include "file_format.h"

namespace filecore {

class IFileSig {
 public:
  virtual ~IFileSig() = default;
  virtual bool operator==(const IFileSig& other) const = 0;

  virtual uint64_t GetFileSize() const = 0;
  virtual FileFormat GetFileFormat() const = 0;
  virtual std::string ToString() const = 0;
};

using IFileSigPtr = std::shared_ptr<IFileSig>;

// IFileSigPtr용 커스텀 해시 함수
struct IFileSigPtrHash {
  std::size_t operator()(const IFileSigPtr& sig) const {
    if (!sig) return 0;
    std::size_t h1 = std::hash<uint64_t>{}(sig->GetFileSize());
    std::size_t h2 = std::hash<int>{}(static_cast<int>(sig->GetFileFormat()));
    std::size_t h3 = std::hash<std::string>{}(sig->ToString());
    return h1 ^ (h2 << 1) ^ (h3 << 2);
  }
};

// IFileSigPtr용 커스텀 비교 함수
struct IFileSigPtrEqual {
  bool operator()(const IFileSigPtr& lhs, const IFileSigPtr& rhs) const {
    if (!lhs || !rhs) return lhs == rhs;
    return *lhs == *rhs;
  }
};

}  // namespace filecore