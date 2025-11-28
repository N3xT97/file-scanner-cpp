#include <gtest/gtest.h>

#include "pe_header32.h"

using namespace filecore;

TEST(PeParserTest, SampleTest) {
  std::string test_file_path =
      "E:\\infected\\BB829A83CC120B89A2B653D4AA4026C6";
  std::ifstream test_file(test_file_path, std::ios::binary);
  ASSERT_TRUE(test_file.is_open());

  PeHeader32Ptr pe_header = PeHeader32::Parse(test_file);
  ASSERT_NE(pe_header, nullptr);

  auto dos_header = pe_header->GetDosHeader();
  ASSERT_NE(dos_header, nullptr);
  std::cout << "DOS Magic: " << std::hex << dos_header->GetMagic() << std::endl;
  std::cout << "Lfanew: " << std::hex << dos_header->GetLfanew() << std::endl;

  auto nt_header = pe_header->GetNtHeader();
  ASSERT_NE(nt_header, nullptr);
  std::cout << "NT Signature: " << std::hex << nt_header->GetFileHeader()
            << std::endl;

  auto file_header = nt_header->GetFileHeader();
  ASSERT_NE(file_header, nullptr);
  std::cout << "NumberOfSections: " << file_header->GetNumberOfSections()
            << std::endl;
  std::cout << "SizeOfOptionalHeader: "
            << file_header->GetSizeOfOptionalHeader() << std::endl;

  auto optional_header32 = pe_header->GetNtHeader()->GetOptionalHeader();
  ASSERT_NE(optional_header32, nullptr);
  std::cout << "AddressOfEntryPoint: " << std::hex
            << optional_header32->GetAddressOfEntryPoint() << std::endl;
  std::cout << "ImageBase: " << std::hex << optional_header32->GetImageBase()
            << std::endl;

  auto section_headers = pe_header->GetSectionHeaders();
  ASSERT_NE(section_headers, nullptr);
  ASSERT_EQ(section_headers->Size(), file_header->GetNumberOfSections());

  auto section_header = section_headers->GetSectionHeader(0);
  ASSERT_NE(section_header, nullptr);
  std::cout << "첫 번째 섹션 Name: " << section_header->GetName() << std::endl;
  std::cout << "첫 번째 섹션 VirtualSize: " << std::hex
            << section_header->GetVirtualSize() << std::endl;
  std::cout << "첫 번째 섹션 VirtualAddress: " << std::hex
            << section_header->GetVirtualAddress() << std::endl;
  std::cout << "첫 번째 섹션 SizeOfRawData: " << std::hex
            << section_header->GetSizeOfRawData() << std::endl;
  std::cout << "첫 번째 섹션 PointerToRawData: " << std::hex
            << section_header->GetPointerToRawData() << std::endl;
}

TEST(PeParserTest, ImportDirectoriesTest) {
  std::string test_file_path =
      "E:\\infected\\BB829A83CC120B89A2B653D4AA4026C6";
  std::ifstream test_file(test_file_path, std::ios::binary);
  ASSERT_TRUE(test_file.is_open());

  PeHeader32Ptr pe_header = PeHeader32::Parse(test_file);
  ASSERT_NE(pe_header, nullptr);

  // Import Directories 가져오기
  auto import_directories = pe_header->GetImportDirectories();
  ASSERT_NE(import_directories, nullptr);

  std::cout << "Number of Import DLLs: " << import_directories->Size()
            << std::endl;

  // 각 DLL의 Import 정보 출력
  for (size_t i = 0; i < import_directories->Size(); ++i) {
    auto import_dir_ptr = import_directories->GetImportDirectory(i);
    ASSERT_NE(import_dir_ptr, nullptr);

    auto import_dir = *import_dir_ptr;
    std::cout << "\n[" << i << "] DLL Name: " << import_dir->GetDllName()
              << std::endl;

    const auto& functions = import_dir->GetImportedFunctions();
    std::cout << "    Number of Functions: " << functions.size() << std::endl;

    for (size_t j = 0; j < functions.size(); ++j) {
      auto func_ptr = functions[j];
      if (func_ptr) {
        std::cout << "    [" << j << "] Hint: " << func_ptr->GetHint()
                  << ", Name: " << func_ptr->GetName() << ", IAT RVA: 0x"
                  << std::hex << func_ptr->GetIatRva() << std::dec << std::endl;
      }
    }
  }
}