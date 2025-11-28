#include <gtest/gtest.h>

#include "file_format_classifier_builder.h"
#include "file_scanner_builder.h"
#include "file_sig_database_builder.h"
#include "file_sig_generator_builder.h"
#include "malware_classifier_builder.h"
#include "pe32_format_detector.h"
#include "pe32_sig_extractor.h"
#include "vir_ransom_detector.h"

using namespace filecore;

TEST(FileScannerTest, ScanDirectory) {
  // 파일 포맷 분류기 생성
  auto file_format_classifier =
      FileFormatClassifierBuilder()
          .AddDetector(std::make_shared<PeFormatDetector>())
          .AddDetector(std::make_shared<Pe32FormatDetector>())
          .Build();
  ASSERT_NE(file_format_classifier, nullptr);

  // 파일 시그니처 생성기 생성
  auto file_sig_generator =
      FileSigGeneratorBuilder()
          .SetFileFormatClassifier(file_format_classifier)
          .AddExtractor(std::make_shared<Pe32SigExtractor>())
          .Build();
  ASSERT_NE(file_sig_generator, nullptr);

  // 파일 시그니처 데이터베이스 생성
  std::string samples_dir = "E:\\samples";
  auto file_sig_database = FileSigDatabaseBuilder()
                               .SetFileFormatClassifier(file_format_classifier)
                               .SetFileSigGenerator(file_sig_generator)
                               .AddDirectory(samples_dir)
                               .Build();
  ASSERT_NE(file_sig_database, nullptr);
  size_t sig_count = file_sig_database->Count();
  EXPECT_GT(sig_count, 0);

  // 맬웨어 분류기 생성
  auto malware_classifier =
      MalwareClassifierBuilder()
          .AddMalwareDetector(std::make_shared<VirRansomDetector>())
          .Build();
  ASSERT_NE(malware_classifier, nullptr);

  auto scanner = FileSigScannerBuilder()
                     .SetFileSigGenerator(file_sig_generator)
                     .SetFileSigDatabase(file_sig_database)
                     .SetMalwareClassifier(malware_classifier)
                     .Build();
  ASSERT_NE(scanner, nullptr);

  std::string test_dir_path = "C:\\dev";
  auto results = scanner->ScanDirectory(test_dir_path);
  ASSERT_FALSE(results.empty());

  for (const auto& result : results) {
    std::cout << "[DETECTED] " << result->GetSignature() << " -> "
              << result->GetFilePath() << "\n";
  }
  std::cout << "추출된 시그니처 수: " << sig_count << "\n";
  std::cout << "탐지된 파일 수: " << results.size() << "\n";
}