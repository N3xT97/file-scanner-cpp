#pragma once

#include <memory>
#include <string>

#include "file_sig_database.h"
#include "file_sig_generator.h"

namespace filecore {

class FileSigDatabaseBuilder {
 public:
  explicit FileSigDatabaseBuilder() = default;
  ~FileSigDatabaseBuilder() = default;
  FileSigDatabaseBuilder(const FileSigDatabaseBuilder&) = delete;
  FileSigDatabaseBuilder& operator=(const FileSigDatabaseBuilder&) = delete;
  FileSigDatabaseBuilder(FileSigDatabaseBuilder&&) = default;
  FileSigDatabaseBuilder& operator=(FileSigDatabaseBuilder&&) = default;

  FileSigDatabaseBuilder& SetFileFormatClassifier(
      FileFormatClassifierPtr classifier);
  FileSigDatabaseBuilder& SetFileSigGenerator(FileSigGeneratorPtr generator);
  FileSigDatabaseBuilder& AddDirectory(const std::string& dir_path);
  FileSigDatabaseBuilder& AddFile(const std::string& file_path);
  FileSigDatabasePtr Build();

 private:
  FileFormatClassifierPtr classifier_;
  FileSigGeneratorPtr generator_;
  std::vector<std::string> file_paths_;
  std::vector<std::string> dir_paths_;
};

}  // namespace filecore