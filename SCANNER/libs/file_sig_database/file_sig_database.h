#pragma once

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "file_format.h"
#include "file_format_classifier.h"
#include "file_sig_generator.h"
#include "file_sig_interface.h"

namespace filecore {

class FileSigDatabase {
 public:
  FileSigDatabase() = default;
  ~FileSigDatabase() = default;
  FileSigDatabase(const FileSigDatabase&) = delete;
  FileSigDatabase& operator=(const FileSigDatabase&) = delete;
  FileSigDatabase(FileSigDatabase&&) = default;
  FileSigDatabase& operator=(FileSigDatabase&&) = default;

  explicit FileSigDatabase(FileFormatClassifierPtr classifier,
                           FileSigGeneratorPtr generator)
      : classifier_(std::move(classifier)), generator_(std::move(generator)) {}

  bool RegisterFromFile(const std::string& file_path);
  bool RegisterFromDirectory(const std::string& dir_path);
  size_t Count() const;
  bool IsContained(IFileSigPtr file_sig) const;

 private:
  FileFormatClassifierPtr classifier_;
  FileSigGeneratorPtr generator_;
  std::unordered_map<
      uint64_t,  // file size
      std::unordered_map<
          FileFormat,
          std::unordered_set<IFileSigPtr, IFileSigPtrHash, IFileSigPtrEqual>>>
      signatures_;
};

using FileSigDatabasePtr = std::shared_ptr<FileSigDatabase>;

}  // namespace filecore