#pragma once

// DLL export/import 매크로 정의
#ifdef _WIN32
#ifdef FILECORE_EXPORTS
#define FILECORE_API __declspec(dllexport)
#else
#define FILECORE_API __declspec(dllimport)
#endif
#else
#define FILECORE_API
#endif
