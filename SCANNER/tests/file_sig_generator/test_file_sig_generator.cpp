#include <gtest/gtest.h>

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#define NOMINMAX
#include <windows.h>

#include "file_format_classifier_builder.h"
#include "file_sig_generator_builder.h"
#include "pe32_format_detector.h"
#include "pe32_sig.h"
#include "pe32_sig_extractor.h"

using namespace filecore;

TEST(FileSigGeneratorTest, RegisterAndExtractor) {
  std::string samples_dir = "E:\\samples\\*";

  FileFormatClassifierPtr classifier =
      FileFormatClassifierBuilder()
          .AddDetector(std::make_shared<Pe32FormatDetector>())
          .Build();

  FileSigGeneratorPtr generator =
      FileSigGeneratorBuilder()
          .SetFileFormatClassifier(classifier)
          .AddExtractor(std::make_shared<Pe32SigExtractor>())
          .Build();

  int file_count = 0;
  int success_count = 0;

  WIN32_FIND_DATAA find_data;
  HANDLE hFind = FindFirstFileA(samples_dir.c_str(), &find_data);
  if (hFind == INVALID_HANDLE_VALUE) {
    std::cout << "samples 폴더를 찾을 수 없습니다.\n";
    ASSERT_TRUE(false);
    return;
  }

  do {
    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
    file_count++;

    std::string filename = find_data.cFileName;
    std::string filepath = "E:\\samples\\" + filename;
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) {
      std::cout << "[FAIL] " << filename << " (파일 열기 실패)\n";
      continue;
    }

    auto file_sig = generator->Generate(file);
    if (!file_sig) {
      std::cout << "[FAIL] " << filename << "\n";
      continue;
    }

    auto pe32_sig = std::dynamic_pointer_cast<Pe32Sig>(file_sig);
    if (!pe32_sig) {
      std::cout << "[FAIL] " << filename << " (PE32 시그니처 아님)\n";
      continue;
    }

    std::cout << "[OK] <" << pe32_sig->ToString() << "> " << filename << "\n";
    success_count++;

  } while (FindNextFileA(hFind, &find_data) != 0);

  FindClose(hFind);

  std::cout << "\n=== Summary ===\n";
  std::cout << "Total files: " << std::dec << file_count << "\n";
  std::cout << "Success: " << success_count << "\n";

  ASSERT_GT(file_count, 0) << "samples 폴더에 파일이 없습니다";
}