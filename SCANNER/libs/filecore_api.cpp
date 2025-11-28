#include "filecore_api.h"

#include <cstring>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "file_format_classifier_builder.h"
#include "file_scan_result.h"
#include "file_scanner.h"
#include "file_scanner_builder.h"
#include "file_sig_database_builder.h"
#include "file_sig_generator_builder.h"
#include "malware_classifier.h"
#include "malware_classifier_builder.h"
#include "pe32_format_detector.h"
#include "pe32_sig_extractor.h"
#include "vir_ransom_detector.h"

using namespace filecore;

// 스캔 결과를 저장하는 구조체
struct ScanResultsWrapper {
  std::vector<FileScanResultPtr> results;
  std::vector<std::string> paths;
  std::vector<std::string> signatures;
};

extern "C" {

FILECORE_API void* CreateClassifier() {
  try {
    auto classifier = FileFormatClassifierBuilder()
                          .AddDetector(std::make_shared<Pe32FormatDetector>())
                          .Build();
    if (!classifier) return nullptr;
    return new FileFormatClassifierPtr(classifier);
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API void* CreateGenerator(void* classifier) {
  if (!classifier) return nullptr;
  try {
    auto cls = static_cast<FileFormatClassifierPtr*>(classifier);
    auto generator = FileSigGeneratorBuilder()
                         .SetFileFormatClassifier(*cls)
                         .AddExtractor(std::make_shared<Pe32SigExtractor>())
                         .Build();
    if (!generator) return nullptr;
    return new FileSigGeneratorPtr(generator);
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API void* CreateDatabase(void* classifier, void* generator,
                                  const char* database_dir) {
  if (!classifier || !generator || !database_dir) return nullptr;
  try {
    auto cls = static_cast<FileFormatClassifierPtr*>(classifier);
    auto gen = static_cast<FileSigGeneratorPtr*>(generator);
    auto database = FileSigDatabaseBuilder()
                        .SetFileFormatClassifier(*cls)
                        .SetFileSigGenerator(*gen)
                        .AddDirectory(std::string(database_dir))
                        .Build();
    if (!database) return nullptr;
    return new FileSigDatabasePtr(database);
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API size_t GetDatabaseCount(void* database) {
  if (!database) return 0;
  try {
    auto db = static_cast<FileSigDatabasePtr*>(database);
    return (*db)->Count();
  } catch (...) {
    return 0;
  }
}

FILECORE_API void* CreateScanner(void* generator, void* database) {
  if (!generator || !database) return nullptr;
  try {
    auto gen = static_cast<FileSigGeneratorPtr*>(generator);
    auto db = static_cast<FileSigDatabasePtr*>(database);

    // Scanner 내부에서 Malware Classifier 생성
    auto malware_classifier =
        MalwareClassifierBuilder()
            .AddMalwareDetector(std::make_shared<VirRansomDetector>())
            .Build();

    auto scanner = FileSigScannerBuilder()
                       .SetMalwareClassifier(malware_classifier)
                       .SetFileSigGenerator(*gen)
                       .SetFileSigDatabase(*db)
                       .Build();
    if (!scanner) return nullptr;
    return new FileSigScannerPtr(scanner);
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API void* ScanDirectory(void* scanner, const char* dir_path) {
  if (!scanner || !dir_path) return nullptr;
  try {
    auto scn = static_cast<FileSigScannerPtr*>(scanner);
    auto results = (*scn)->ScanDirectory(std::string(dir_path));

    auto* wrapper = new ScanResultsWrapper();
    wrapper->results = results;

    // 문자열 복사 (포인터 안정성)
    for (const auto& res : results) {
      wrapper->paths.push_back(res->GetFilePath());
      wrapper->signatures.push_back(res->GetSignature());
    }

    return wrapper;
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API void* ScanFile(void* scanner, const char* file_path) {
  if (!scanner || !file_path) return nullptr;
  try {
    auto scn = static_cast<FileSigScannerPtr*>(scanner);
    auto result = (*scn)->ScanFile(std::string(file_path));
    if (!result) return nullptr;

    auto* wrapper = new ScanResultsWrapper();
    wrapper->results.push_back(result);
    wrapper->paths.push_back(result->GetFilePath());
    wrapper->signatures.push_back(result->GetSignature());

    return wrapper;
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API size_t GetResultCount(void* results) {
  if (!results) return 0;
  try {
    auto* wrapper = static_cast<ScanResultsWrapper*>(results);
    return wrapper->results.size();
  } catch (...) {
    return 0;
  }
}

FILECORE_API const char* GetResultPath(void* results, size_t index) {
  if (!results) return nullptr;
  try {
    auto* wrapper = static_cast<ScanResultsWrapper*>(results);
    if (index >= wrapper->paths.size()) return nullptr;
    return wrapper->paths[index].c_str();
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API const char* GetResultSig(void* results, size_t index) {
  if (!results) return nullptr;
  try {
    auto* wrapper = static_cast<ScanResultsWrapper*>(results);
    if (index >= wrapper->signatures.size()) return nullptr;
    return wrapper->signatures[index].c_str();
  } catch (...) {
    return nullptr;
  }
}

FILECORE_API void FreeResults(void* results) {
  if (!results) return;
  try {
    auto* wrapper = static_cast<ScanResultsWrapper*>(results);
    delete wrapper;
  } catch (...) {
  }
}

FILECORE_API void FreeObject(void* obj) {
  if (!obj) return;
  try {
    delete static_cast<void**>(obj);
  } catch (...) {
  }
}

}  // extern "C"
