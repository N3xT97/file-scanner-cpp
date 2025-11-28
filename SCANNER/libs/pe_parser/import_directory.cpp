#include "import_directory.h"

namespace filecore {

ImportedFunctionPtr ImportedFunction::Parse(std::ifstream& file,
                                            const uint32_t iat_rva,
                                            const AddrResolver& addr_resolver) {
  std::streampos original_pos = file.tellg();
  file.clear();

  ImportedFunctionPtr imported_function = nullptr;
  do {
    // IAT 엔트리의 offset 계산
    uint32_t iat_offset = addr_resolver.RvaToOffset(iat_rva);
    if (iat_offset == 0) break;

    // IAT 엔트리 읽기 (IMAGE_IMPORT_BY_NAME의 RVA를 가리킴)
    file.seekg(iat_offset);
    if (!file) break;

    uint32_t import_by_name_rva = 0;
    file.read(reinterpret_cast<char*>(&import_by_name_rva),
              sizeof(import_by_name_rva));
    if (!file) break;

    // IMAGE_IMPORT_BY_NAME의 offset 계산
    uint32_t import_by_name_offset =
        addr_resolver.RvaToOffset(import_by_name_rva);
    if (import_by_name_offset == 0) break;

    // IMAGE_IMPORT_BY_NAME 읽기
    file.seekg(import_by_name_offset);
    if (!file) break;

    // IMAGE_IMPORT_BY_NAME 구조: WORD Hint + BYTE Name[]
    uint16_t hint = 0;
    file.read(reinterpret_cast<char*>(&hint), sizeof(hint));
    if (!file) break;

    // 함수 이름 읽기 (최대 256자까지)
    char func_name_buffer[256] = {0};
    file.getline(func_name_buffer, sizeof(func_name_buffer), '\0');
    if (!file && !file.eof()) break;
    file.clear();

    std::string func_name(func_name_buffer);
    if (func_name.empty()) break;

    imported_function = ImportedFunctionPtr(new ImportedFunction(
        hint, std::move(func_name), iat_rva));  // IAT 엔트리의 RVA 저장
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return imported_function;
}

ImportDirectoryPtr filecore::ImportDirectory::Parse(
    std::ifstream& file, const uint32_t offset,
    const AddrResolver& addr_resolver) {
  std::streampos original_pos = file.tellg();
  file.clear();

  ImportDirectoryPtr import_directory = nullptr;
  do {
    file.seekg(offset);
    if (!file) break;

    IMAGE_IMPORT_DESCRIPTOR import_descriptor_data;
    file.read(reinterpret_cast<char*>(&import_descriptor_data),
              sizeof(import_descriptor_data));
    if (!file) break;

    // DLL 이름 읽기
    uint32_t name_rva = import_descriptor_data.Name;
    if (name_rva == 0) break;

    uint32_t name_offset = addr_resolver.RvaToOffset(name_rva);
    if (name_offset == 0) break;

    file.seekg(name_offset);
    if (!file) break;

    // DLL 이름 읽기 (최대 256자까지, null-terminated)
    char dll_name_buffer[256] = {0};
    file.getline(dll_name_buffer, sizeof(dll_name_buffer), '\0');
    if (!file && !file.eof()) break;  // 읽기 실패 (eof는 정상)
    file.clear();                     // eof 플래그 클리어

    std::string dll_name(dll_name_buffer);
    if (dll_name.empty()) break;

    // Import Name Table에서 함수 이름들 읽기
    std::vector<ImportedFunctionPtr> imported_functions;
    uint32_t iat_rva = import_descriptor_data.FirstThunk;  // IAT RVA
    if (iat_rva == 0) break;

    uint32_t iat_offset = addr_resolver.RvaToOffset(iat_rva);
    if (iat_offset == 0) break;

    file.seekg(iat_offset);
    if (!file) break;

    uint32_t current_iat_rva = iat_rva;  // 현재 IAT 엔트리의 RVA
    while (true) {
      uint32_t thunk_data;
      file.read(reinterpret_cast<char*>(&thunk_data), sizeof(thunk_data));
      if (!file) break;

      // NULL 엔트리면 종료
      if (thunk_data == 0) break;

      // MSB가 1이면 ordinal import, 0이면 name import
      if (thunk_data & 0x80000000) {
        current_iat_rva += sizeof(uint32_t);
        continue;
      }

      // Name import - thunk_data는 IMAGE_IMPORT_BY_NAME의 RVA
      uint32_t func_offset = addr_resolver.RvaToOffset(thunk_data);
      if (func_offset == 0) {
        current_iat_rva += sizeof(uint32_t);
        continue;
      }

      ImportedFunctionPtr imported_function =
          ImportedFunction::Parse(file, current_iat_rva, addr_resolver);
      if (!imported_function) {
        current_iat_rva += sizeof(uint32_t);
        continue;
      }

      imported_functions.push_back(std::move(imported_function));
      current_iat_rva += sizeof(uint32_t);  // 다음 IAT 엔트리로
    }

    import_directory = ImportDirectoryPtr(
        new ImportDirectory(import_descriptor_data, std::move(dll_name),
                            std::move(imported_functions)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return import_directory;
}

const ImportedFunctionPtr* ImportDirectory::GetImportedFunction(
    const std::string& name) const {
  for (const auto& func : imported_functions_) {
    if (func->GetName() == name) {
      return &func;
    }
  }
  return nullptr;
}

}  // namespace filecore