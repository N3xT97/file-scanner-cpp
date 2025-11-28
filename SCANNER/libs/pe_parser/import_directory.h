#pragma once

#include <windows.h>

#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "addr_resolver.h"

namespace filecore {

class ImportedFunction;
using ImportedFunctionPtr = std::shared_ptr<ImportedFunction>;

class ImportedFunction {
 public:
  ImportedFunction() = delete;
  ~ImportedFunction() = default;
  ImportedFunction(const ImportedFunction&) = delete;
  ImportedFunction& operator=(const ImportedFunction&) = delete;
  ImportedFunction(ImportedFunction&&) = default;
  ImportedFunction& operator=(ImportedFunction&&) = default;

  static ImportedFunctionPtr Parse(std::ifstream& file, const uint32_t iat_rva,
                                   const AddrResolver& addr_resolver);

  uint16_t GetHint() const { return hint_; }
  const std::string& GetName() const { return name_; }
  uint32_t GetIatRva() const { return iat_rva_; }  // IAT 엔트리의 RVA

 private:
  ImportedFunction(uint16_t hint, std::string name, uint32_t iat_rva)
      : hint_(hint), name_(std::move(name)), iat_rva_(iat_rva) {}

  uint16_t hint_;
  std::string name_;
  uint32_t iat_rva_;  // IAT 엔트리의 RVA (FirstThunk + offset)
};

class ImportDirectory;
using ImportDirectoryPtr = std::shared_ptr<ImportDirectory>;

class ImportDirectory {
 public:
  ImportDirectory() = delete;
  ~ImportDirectory() = default;
  ImportDirectory(const ImportDirectory&) = delete;
  ImportDirectory& operator=(const ImportDirectory&) = delete;
  ImportDirectory(ImportDirectory&&) = default;
  ImportDirectory& operator=(ImportDirectory&&) = default;

  static ImportDirectoryPtr Parse(std::ifstream& file, const uint32_t offset,
                                  const AddrResolver& addr_resolver);

  const std::string& GetDllName() const { return dll_name_; }
  const std::vector<ImportedFunctionPtr>& GetImportedFunctions() const {
    return imported_functions_;
  }
  const ImportedFunctionPtr* GetImportedFunction(const std::string& name) const;

 private:
  explicit ImportDirectory(
      const IMAGE_IMPORT_DESCRIPTOR& import_descriptor, std::string dll_name,
      std::vector<ImportedFunctionPtr>&& imported_functions)
      : import_descriptor_(import_descriptor),
        dll_name_(std::move(dll_name)),
        imported_functions_(std::move(imported_functions)) {}

  IMAGE_IMPORT_DESCRIPTOR import_descriptor_;
  std::string dll_name_;
  std::vector<ImportedFunctionPtr> imported_functions_;
};

}  // namespace filecore