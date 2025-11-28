#include <gtest/gtest.h>

#include "file_format_classifier_builder.h"
#include "file_sig_database_builder.h"
#include "file_sig_generator_builder.h"
#include "pe32_format_detector.h"
#include "pe32_sig_extractor.h"

using namespace filecore;

TEST(FileSigSetTest, BuildFromDirectory) {
  std::string samples_dir = "E:\\samples";

  auto classifier = FileFormatClassifierBuilder()
                        .AddDetector(std::make_shared<Pe32FormatDetector>())
                        .Build();

  auto generator = FileSigGeneratorBuilder()
                       .SetFileFormatClassifier(classifier)
                       .AddExtractor(std::make_shared<Pe32SigExtractor>())
                       .Build();

  auto database = FileSigDatabaseBuilder()
                      .SetFileFormatClassifier(classifier)
                      .SetFileSigGenerator(generator)
                      .AddDirectory(samples_dir)
                      .Build();

  ASSERT_NE(database, nullptr);

  size_t sig_count = database->Count();
  std::cout << "등록된 시그니처 개수: " << sig_count << std::endl;
  ASSERT_GT(sig_count, 0);

  std::string test_file_path =
      samples_dir +
      "\\admin.exe.64f04ccd27271961b8e4a5da12b54eb6.XP-32-ENG";
  std::ifstream test_file(test_file_path, std::ios::binary);
  ASSERT_TRUE(test_file.is_open());

  auto test_file_sig = generator->Generate(test_file);
  ASSERT_NE(test_file_sig, nullptr);

  bool is_contained = database->IsContained(test_file_sig);
  ASSERT_TRUE(is_contained);

  std::cout << "조회된 시그니처: " << test_file_sig->ToString() << std::endl;
}