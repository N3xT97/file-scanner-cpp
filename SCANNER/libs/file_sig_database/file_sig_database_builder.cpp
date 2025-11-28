#include "file_sig_database_builder.h"

#define NOMINMAX
#include <windows.h>

#include <fstream>
#include <iostream>

namespace filecore {
FileSigDatabaseBuilder& FileSigDatabaseBuilder::SetFileFormatClassifier(
    FileFormatClassifierPtr classifier) {
  classifier_ = classifier;
  return *this;
}

FileSigDatabaseBuilder& FileSigDatabaseBuilder::SetFileSigGenerator(
    FileSigGeneratorPtr generator) {
  generator_ = generator;
  return *this;
}

FileSigDatabaseBuilder& FileSigDatabaseBuilder::AddDirectory(
    const std::string& dir_path) {
  dir_paths_.push_back(dir_path);
  return *this;
}

FileSigDatabaseBuilder& FileSigDatabaseBuilder::AddFile(
    const std::string& file_path) {
  file_paths_.push_back(file_path);
  return *this;
}

FileSigDatabasePtr FileSigDatabaseBuilder::Build() {
  if (!generator_) return nullptr;

  FileSigDatabasePtr database =
      std::make_shared<FileSigDatabase>(classifier_, generator_);

  for (const auto& dirpath : dir_paths_) {
    database->RegisterFromDirectory(dirpath);
  }

  for (const auto& file_path : file_paths_) {
    bool result = database->RegisterFromFile(file_path);
    if (!result) {
      // std::cerr << "[FAIL TO REGISTER] " << file_path << std::endl;
    }
  }

  return database;
}

}  // namespace filecore
