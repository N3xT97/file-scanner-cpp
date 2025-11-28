#pragma once

#include <stddef.h>

#include "filecore_export.h"

#ifdef __cplusplus
extern "C" {
#endif

// C API - 분류기 생성
FILECORE_API void* CreateClassifier();

// C API - 생성기 생성
FILECORE_API void* CreateGenerator(void* classifier);

// C API - 데이터베이스 생성 및 구축
FILECORE_API void* CreateDatabase(void* classifier, void* generator,
                                  const char* database_dir);

// C API - 데이터베이스 시그니처 수 반환
FILECORE_API size_t GetDatabaseCount(void* database);

// C API - 스캐너 생성
FILECORE_API void* CreateScanner(void* generator, void* database);

// C API - 디렉토리 스캔
FILECORE_API void* ScanDirectory(void* scanner, const char* dir_path);

// C API - 파일 스캔
FILECORE_API void* ScanFile(void* scanner, const char* file_path);

// C API - 스캔 결과 개수 반환
FILECORE_API size_t GetResultCount(void* results);

// C API - 스캔 결과 파일 경로 반환
FILECORE_API const char* GetResultPath(void* results, size_t index);

// C API - 스캔 결과 시그니처 반환
FILECORE_API const char* GetResultSig(void* results, size_t index);

// C API - 스캔 결과 메모리 해제
FILECORE_API void FreeResults(void* results);

// C API - 객체 메모리 해제
FILECORE_API void FreeObject(void* obj);

#ifdef __cplusplus
}
#endif
