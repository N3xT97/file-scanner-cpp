#include "file_format.h"

namespace filecore {

const char* FileFormatToString(FileFormat format) {
  switch (format) {
    case FileFormat::kPe32:
      return "PE32";
    case FileFormat::kPe64:
      return "PE64";
    case FileFormat::kUnknown:
      return "Unknown";
    default:
      return "Invalid";
  }
}

}  // namespace filecore
