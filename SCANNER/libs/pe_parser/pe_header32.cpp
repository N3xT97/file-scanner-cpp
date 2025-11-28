#include "pe_header32.h"

namespace filecore {

bool PeHeader32::IsPe32(std::ifstream& file) {
  std::streampos original_pos = file.tellg();
  file.clear();

  auto dos_header = DosHeader::Parse(file);
  if (!dos_header) return false;

  auto nt_header = NtHeader32::Parse(file, dos_header->GetLfanew());
  if (!nt_header) return false;

  file.seekg(original_pos);
  file.clear();
  return true;
}

PeHeader32Ptr PeHeader32::Parse(std::ifstream& file) {
  std::streampos original_pos = file.tellg();
  file.clear();

  PeHeader32Ptr result = nullptr;
  do {
    // DOS Header 파싱
    auto dos_header = DosHeader::Parse(file);
    if (!dos_header) break;

    // NT Header 파싱 (File Header, Optional Header, Data Directories 포함)
    auto nt_header = NtHeader32::Parse(file, dos_header->GetLfanew());
    if (!nt_header) break;

    // Section Headers 파싱
    auto file_header = nt_header->GetFileHeader();
    uint32_t section_table_offset = dos_header->GetLfanew() + 4 +
                                    sizeof(IMAGE_FILE_HEADER) +
                                    file_header->GetSizeOfOptionalHeader();
    uint16_t number_of_sections = file_header->GetNumberOfSections();
    auto section_headers =
        SectionHeaders::Parse(file, section_table_offset, number_of_sections);
    if (!section_headers) break;

    // Address Resolver 생성
    AddrResolverPtr addr_resolver =
        std::make_shared<AddrResolver>(section_headers);

    // Import Directories 파싱 (선택적)
    ImportDirectoriesPtr import_directories = nullptr;
    auto data_directories =
        nt_header->GetOptionalHeader()->GetDataDirectories();
    auto import_dir_entry =
        data_directories->GetDataDirectory(DataDirectoryIndex::kImportTable);

    if (import_dir_entry && import_dir_entry->GetRva() != 0) {
      uint32_t import_table_offset =
          addr_resolver->RvaToOffset(import_dir_entry->GetRva());
      if (import_table_offset != 0) {
        import_directories =
            ImportDirectories::Parse(file, import_table_offset, *addr_resolver);
      }
    }

    result = PeHeader32Ptr(new PeHeader32(
        std::move(dos_header), std::move(nt_header), std::move(section_headers),
        std::move(addr_resolver), std::move(import_directories)));
  } while (false);

  file.seekg(original_pos);
  file.clear();
  return result;
}

}  // namespace filecore