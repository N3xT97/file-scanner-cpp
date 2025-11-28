## 🛠 기술 스택

- **언어**: C++11 (strict)
- **플랫폼**: Windows
- **빌드 시스템**: CMake 3.14+
- **테스트 프레임워크**: Google Test(gtest)

## 🗂 실행 형식

```
file_scanner.exe <database_dir> <scan_target> [num_threads]
  database_dir: 시그니처 데이터베이스를 구축할 디렉토리
  scan_target: 스캔할 파일 또는 디렉토리 경로
  num_threads: 스캔에 사용할 스레드 수 (기본값: 2)
```

## 🧪 실행 로그 예시

```
[*] 사용할 스레드 수: 4
[*] filecore.dll 로드 중...
[*] DLL 로드 성공
[*] 파일 포맷 분류기 초기화 중...
[*] 시그니처 생성기 초기화 중...
[*] 시그니처 데이터베이스 구축 중...
[*] 데이터베이스 디렉토리: E:\SCANNER\samples
[*] 데이터베이스에 등록된 시그니처 수: 746
[*] 스캐너 초기화 중...
[*] 파일 수집 중: C:\
[*] 4개의 워커 스레드 시작...
========================================
========================================
[*] 스캔 완료
[*] 처리된 파일 수: 1000
[*] 발견된 파일 수: 750
[*] 소요 시간: 12456 ms

[발견된 파일 목록]

...

[744] C:\infected\aaaa_Ax2000.doc.ex_
  시그니처: Virransom
[745] C:\SCANNER\samples\zeeverm.dll.c367678119b1f5ff74cefc955ed93b0e.XP-64-ENG
  시그니처: PE32|S(00004677)|EP(00000480)|EPSH(0e2a4b84)
[746] C:\SCANNER\samples\zonelibM.dll.9dfa1ce15b7845a42f1af28627339cbf.XP-64-ENG
  시그니처: PE32|S(00013894)|EP(0000209b)|EPSH(2346606a)
[747] C:\SCANNER\samples\zoneoc.dll.a51f7f0a8daf2b68bffc3dadd25c9a21.XP-32-KOR
  시그니처: PE32|S(00008261)|EP(0000049c)|EPSH(1090ae6d)
[748] C:\infected\BB829A83CC120B89A2B653D4AA4026C6
  시그니처: Virransom
```

## 🔗 인터페이스

```cpp
// filecore_api.h - C API 선언

#ifdef __cplusplus
extern "C" {
#endif

// ===== 객체 생성 =====
// 파일 포맷 분류기 생성 (PE32 탐지기 등록됨)
FILECORE_API void* CreateClassifier();

// 시그니처 생성기 생성 (PE32 추출기 등록됨)
FILECORE_API void* CreateGenerator(void* classifier);

// 시그니처 데이터베이스 생성 및 구축
// database_dir: 시그니처를 수집할 디렉토리 경로
FILECORE_API void* CreateDatabase(void* classifier, void* generator, 
                                  const char* database_dir);

// 파일 스캐너 생성 (내부에서 MalwareClassifier 자동 생성)
FILECORE_API void* CreateScanner(void* generator, void* database);

// ===== 데이터베이스 조회 =====
// 데이터베이스에 등록된 시그니처 수 반환
FILECORE_API size_t GetDatabaseCount(void* database);

// ===== 스캔 작업 =====
// 디렉토리 재귀 스캔 (복수 파일)
FILECORE_API void* ScanDirectory(void* scanner, const char* dir_path);

// 단일 파일 스캔
FILECORE_API void* ScanFile(void* scanner, const char* file_path);

// ===== 결과 조회 =====
// 스캔 결과 개수 반환
FILECORE_API size_t GetResultCount(void* results);

// 스캔 결과의 파일 경로 반환 (index: 0-based)
FILECORE_API const char* GetResultPath(void* results, size_t index);

// 스캔 결과의 시그니처 문자열 반환
// 악성코드: "VirrRansom"
// 알려진 파일: "PE32|S(...)|EP(...)|EPSH(...)"
FILECORE_API const char* GetResultSig(void* results, size_t index);

// ===== 메모리 관리 =====
// 스캔 결과 메모리 해제
FILECORE_API void FreeResults(void* results);

// 일반 객체 메모리 해제
FILECORE_API void FreeObject(void* obj);

#ifdef __cplusplus
}
#endif
```

## ▶️ API 사용 흐름

```cpp

// 1. 초기화
void* classifier = CreateClassifier();
void* generator = CreateGenerator(classifier);
void* database = CreateDatabase(classifier, generator, "E:\\samples");
void* scanner = CreateScanner(generator, database);

// 2. 데이터베이스 확인
size_t sig_count = GetDatabaseCount(database);
printf("Signatures: %zu\n", sig_count);

// 3. 파일 스캔
void* results = ScanDirectory(scanner, "C:\\Windows\\System32\\");

// 4. 결과 처리
size_t count = GetResultCount(results);
for (size_t i = 0; i < count; ++i) {
    const char* path = GetResultPath(results, i);
    const char* sig = GetResultSig(results, i);
    printf("[%zu] %s -> %s\n", i + 1, path, sig);
}

// 5. 메모리 해제
FreeResults(results);
FreeObject(generator);
FreeObject(database);
FreeObject(scanner);
```

# 📌 설계

## 🔸 file_scanner.exe 구조

```mermaid
graph TB
    subgraph "file_scanner.exe"
        MAIN[main 함수]

        subgraph "스레드"
            COLLECTOR[Collector Thread<br/>파일 수집]
            WORKERS[Worker Threads<br/>병렬 스캔]
        end

        subgraph "동기화 구조"
            QUEUE[FileQueue<br/>스레드 안전 큐]
            RESULTS[ThreadSafeResults<br/>결과 컨테이너]
        end
    end

    MAIN --> COLLECTOR
    MAIN --> WORKERS
    COLLECTOR -->|Push| QUEUE
    WORKERS -->|Pop| QUEUE
    WORKERS -->|AddResult| RESULTS
    WORKERS -.->|DLL API 호출| DLL

```

**스캔 우선순위**:

1. **코드 진단 우선**: VirRansom 탐지 시 즉시 반환 (시그니처 검사 생략)
2. **시그니처 진단**: 코드 진단이 안될 경우에만 수행
3. **결과 반환**: 둘 중 하나라도 매칭되면 `FileScanResult` 반환
4. **null 반환**: 둘 다 매칭 안되면 `nullptr` 반환

## 🔸 filecore.dll 구조

### **구조도**

```mermaid
graph TB
    subgraph "filecore.dll - 코어 라이브러리"
        FileSigScanner[file_scanner<br/>파일 스캐너]

        subgraph "코드 진단 계층"
            MalwareClassifier[malware_classifier<br/>악성코드 분류기]
            VirRansomDetector[vir_ransom_detector<br/>VirRansom 탐지기]
        end

        subgraph "시그니처 진단 계층"
            FileSigDatabase[file_sig_database<br/>시그니처 DB]
            FileSigGenerator[file_sig_generator<br/>시그니처 생성]
            Pe32SigExtractor[pe32_sig_extractor<br/>시그니처 추출]
        end

        subgraph "지원 모듈"
            FileFormatClassifier[file_format_classifier<br/>파일 포맷 분류]
            Pe32Header[pe_parser<br/>PE 파일 파서]
        end
    end

    FileSigScanner --> FileSigDatabase 
    FileSigScanner --> MalwareClassifier 
    MalwareClassifier --> VirRansomDetector  
    VirRansomDetector --> FileFormatClassifier
    VirRansomDetector --> Pe32Header
    FileSigDatabase --> FileSigGenerator 
    FileSigGenerator --> FileFormatClassifier
    FileSigGenerator --> Pe32SigExtractor 
    Pe32SigExtractor --> Pe32Header
    FileFormatClassifier --> Pe32Header
    

```

### 주요 클래스

```markdown
### FileSigScanner (file_scanner.h)
```cpp
class FileSigScanner {
  FileScanResultPtr ScanFile(const std::string& file_path) const;
  std::vector<FileScanResultPtr> ScanDirectory(
      const std::string& dir_path) const;

 private:
  MalwareClassifierPtr malware_classifier_;
  FileSigGeneratorPtr file_sig_generator_;
  FileSigDatabasePtr file_sig_database_;

  std::string CheckMalware(std::ifstream& file) const;
  std::string CheckFileSig(std::ifstream& file) const;
};
```

### MalwareClassifier (malware_classifier.h)
```cpp
class MalwareClassifier final {
 public:
  void Register(IMalwareDetectorPtr detector);
  IMalwareDetectorPtr GetMalwareDetector(MalwareType type) const;
  MalwareTypePtr Classify(std::ifstream& file) const;

 private:
  std::unordered_map<MalwareType, IMalwareDetectorPtr> detectors_;
};
```

### VirRansomDetector (vir_ransom_detector.h)
```cpp
class VirRansomDetector final : public IMalwareDetector {
 public:
  bool IsDetected(std::ifstream& file) override;

  bool IsFileHeaderMatched(std::ifstream& file,
                           const PeHeader32& pe_header) const;
  bool IsCodePattern1Matched(std::ifstream& file, const PeHeader32& pe_header,
                             uint32_t ep_offset,
                             const std::vector<uint8_t>& ep_buffer) const;
  bool IsSecondCallVirtualAlloc(std::ifstream& file,
                                const PeHeader32& pe_header, uint32_t ep_offset,
                                const std::vector<uint8_t>& ep_buffer) const;
  bool IsCodePattern2Matched(std::ifstream& file, const PeHeader32& pe_header,
                             const uint32_t ep_offset,
                             const std::vector<uint8_t>& ep_buffer) const;

 private:
  FileFormatClassifierPtr classifier_;
};

```

### FileSigDatabase (file_sig_database.h)
```cpp
class FileSigDatabase {
 public:
  bool RegisterFromFile(const std::string& file_path);
  bool RegisterFromDirectory(const std::string& dir_path);
  
  bool IsContained(IFileSigPtr file_sig) const;

 private:
  FileFormatClassifierPtr classifier_;
  FileSigGeneratorPtr generator_;
  
  std::unordered_map<
      uint64_t,  // file size
      std::unordered_map<
          FileFormat,
          std::unordered_set<IFileSigPtr, IFileSigPtrHash, IFileSigPtrEqual>>>
      signatures_;
};
```

### FileSigGenerator (file_sig_generator.h)
```cpp
class FileSigGenerator final {
 public:
  IFileSigPtr Generate(std::ifstream& file_stream) const;
  void Register(IFileSigExtractorPtr extractor);
  IFileSigExtractorPtr GetExtractor(FileFormat file_format) const;

 private:
  FileFormatClassifierPtr classifier_;
  
  std::unordered_map<FileFormat, IFileSigExtractorPtr> extractors_;
};
```

### Pe32SigExtractor (pe32_sig_extractor.h)
```cpp
class Pe32SigExtractor final : public IFileSigExtractor {
 public:
  IFileSigPtr ExtractAll(std::ifstream& file) const override;

  Pe32SigEpOffsetPtr ExtractEpOffset(std::ifstream& file,
                                     const PeHeader32& pe_header) const;
  Pe32SigEpSectionHashPtr ExtractEpSectionHash(
      std::ifstream& file, const PeHeader32& pe_header) const;
};
```

### PE32Sig (pe32_sig.h)
```cpp
class Pe32Sig final : public IFileSig {
 public:
  uint64_t GetFileSize() const override;
  FileFormat GetFileFormat() const override;
  std::string ToString() const override;

  bool operator==(const IFileSig& other) const override;

  uint32_t GetEpRva() const;
  uint32_t GetEpSectionHash() const;

 private:
  uint64_t file_size_;
  FileFormat file_format_;
  uint32_t ep_rva_;
  uint32_t ep_section_hash_;
};
```

### FileFormatClassifier (file_format_classifier.h)
```cpp
class MalwareClassifier final {
 public:
  void Register(IMalwareDetectorPtr detector);
  IMalwareDetectorPtr GetMalwareDetector(MalwareType type) const;
  MalwareTypePtr Classify(std::ifstream& file) const;

 private:
  std::unordered_map<MalwareType, IMalwareDetectorPtr> detectors_;
};
```

### Pe32FormatDetector (pe32_format_detector.h)
```cpp
class Pe32FormatDetector final : public IFileFormatDetector {
 public:
  bool IsDetected(std::ifstream& file) const override;
};
```

### PeHeader32 (pe_header32.h)
```cpp
class PeHeader32 {
 public:
  static PeHeader32Ptr Parse(std::ifstream& file);
  static bool IsPe32(std::ifstream& file);

  DosHeaderPtr GetDosHeader() const;
  NtHeader32Ptr GetNtHeader() const;
  FileHeaderPtr GetFileHeader() const;
  OptionalHeader32Ptr GetOptionalHeader() const;
  SectionHeadersPtr GetSectionHeaders() const;
  AddrResolverPtr GetAddrResolver() const;
  ImportDirectoriesPtr GetImportDirectories() const;

  uint32_t RvaToOffset(uint32_t rva) const;
  uint32_t OffsetToRva(uint32_t offset) const;

 private:
  DosHeaderPtr dos_header_;
  NtHeader32Ptr nt_header_;
  SectionHeadersPtr section_headers_;

  AddrResolverPtr addr_resolver_;

  ImportDirectoriesPtr import_directories_;
};
```
```

### 폴더 구조

```markdown
project/
├── libs/
│   ├── filecore_api.h                          # C API 선언 (extern "C")
│   ├── filecore_api.cpp                        # C API 구현 (Builder 패턴 사용)
│   ├── filecore_export.h                       # DLL export/import 매크로
│   ├── CMakeLists.txt                          # SHARED 라이브러리 빌드
│   │
│   ├── file_format_classifier/
│   │   ├── file_format_classifier.h            # 파일 포맷 분류기
│   │   ├── file_format_classifier_builder.h    # Builder 패턴
│   │   ├── file_format_detector_interface.h    # 탐지기 인터페이스
│   │   ├── pe_format_detector.h                # PE 탐지기
│   │   ├── pe32_format_detector.h              # PE32 탐지기
│   │   ├── file_format.h                       # FileFormat enum
│   │   └── CMakeLists.txt                      # OBJECT 라이브러리
│   │
│   ├── file_sig_generator/
│   │   ├── file_sig_generator.h                # 시그니처 생성기
│   │   ├── file_sig_generator_builder.h        # Builder 패턴
│   │   ├── file_sig_interface.h                # 시그니처 인터페이스
│   │   ├── file_sig_extractor_interface.h      # 추출기 인터페이스
│   │   ├── pe32_sig.h                          # PE32 시그니처
│   │   ├── pe32_sig_extractor.h                # PE32 추출기
│   │   └── CMakeLists.txt                      # OBJECT 라이브러리
│   │
│   ├── file_sig_database/
│   │   ├── file_sig_database.h                 # 시그니처 데이터베이스
│   │   ├── file_sig_database_builder.h         # Builder 패턴
│   │   └── CMakeLists.txt                      # OBJECT 라이브러리
│   │
│   ├── file_scanner/
│   │   ├── file_scanner.h                      # 파일 스캐너
│   │   ├── file_scanner_builder.h              # Builder 패턴
│   │   ├── file_scan_result.h                  # 스캔 결과
│   │   └── CMakeLists.txt                      # OBJECT 라이브러리
│   │
│   ├── malware_classifier/
│   │   ├── malware_classifier.h                # 악성코드 분류기
│   │   ├── malware_classifier_builder.h        # Builder 패턴
│   │   ├── malware_detector_interface.h        # 탐지기 인터페이스
│   │   ├── malware_type.h                      # MalwareType enum
│   │   ├── vir_ransom_detector.h               # VirRansom 탐지기
│   │   ├── vir_ransom_detector.cpp             # 4단계 탐지 로직
│   │   └── CMakeLists.txt                      # OBJECT 라이브러리
│   │
│   └── pe_parser/
│       ├── pe_header32.h                       # PE32 헤더 구조체
│       ├── addr_resolver.h                     # RVA <-> Offset 변환
│       ├── data_directories.h                  
│       ├── data_directory.h                   
│       ├── dos_header.h
│       ├── file_header.h
│       ├── import_directories.h
│       ├── import_directory.h
│       ├── nt_header32.h
│       ├── optional_header32.h
│       ├── section_header.h
│       ├── section_headers.h
│       └── CMakeLists.txt                      # OBJECT 라이브러리
│
├── apps/
│   ├── main.cpp                                # 멀티스레드 스캐너
│   └── CMakeLists.txt                          # EXECUTABLE 빌드
│
├── tests/
│   ├── file_format_classifier/
│   │   └── test_file_format_classifier.cpp     # 포맷 분류 테스트
│   ├── file_sig_generator/
│   │   └── test_file_sig_generator.cpp         # 시그니처 생성 테스트
│   ├── file_sig_database/
│   │   └── test_file_sig_database.cpp          # 데이터베이스 테스트
│   ├── file_scanner/
│   │   └── test_file_scanner.cpp               # 스캐너 통합 테스트
│   ├── malware_classifier/
│   │   └── test_malware_classifier.cpp         # VirRansom 탐지 테스트
│   ├── pe_parser/
│   │   └── test_pe_parser.cpp                  # PE 파서 테스트
│   └── CMakeLists.txt                          # Google Test 통합
│
├── samples/                                    # 시그니처 데이터베이스용 샘플 파일
│   ├── ACEODDBS.DLL.208eda4f...
│   ├── admin.exe.64f04ccd...
│   └── ... 
│
└── CMakeLists.txt                              # 루트 CMake 설정
```

# 📌 PE32 시그니처

## 🔸데이터베이스 구조

```mermaid
graph TB
    subgraph "signatures_ : unordered_map"
        SIZE1[파일 크기: 12345]
        SIZE2[파일 크기: 67890]
        
        subgraph "포맷맵 1"
            FMT1A[PE32]
            FMT1B[PE64]
            
            subgraph "시그니처 집합 1A"
                SIG1A1[PE32Sig 1]
                SIG1A2[PE32Sig 2]
                SIG1A3[PE32Sig 3]
            end
            
            FMT1A --> SIG1A1
            FMT1A --> SIG1A2
            FMT1A --> SIG1A3
        end
        
        subgraph "포맷맵 2"
            FMT2A[PE32]
            
            subgraph "시그니처 집합 2A"
                SIG2A1[PE32Sig 4]
                SIG2A2[PE32Sig 5]
            end
            
            FMT2A --> SIG2A1
            FMT2A --> SIG2A2
        end
        
        SIZE1 --> FMT1A
        SIZE1 --> FMT1B
        SIZE2 --> FMT2A
    end
```

### 계층 구조

```cpp
Level 1: 파일 크기로 분류 (uint64_t)
    └─ Level 2: 파일 포맷으로 분류 (FileFormat)
        └─ Level 3: 시그니처 집합 (unordered_set<IFileSigPtr>)
```

### **검색 복잡도**

- 평균: O(1) - 파일 크기와 포맷으로 즉시 접근
- 최악: O(n) - 동일 크기/포맷의 시그니처 비교

## 🔸PE32 시그니처

### **PE32 시그니처 필드**

1. `file_size_` : 파일 크기 (8바이트)
2. `file_format_` : 파일 포맷
3. `entry_point_` : 엔트리포인트 RVA (4바이트)
4. `entry_point_section_hash_` : 엔트리포인트에서 0x1000 크기만큼 FNV-1a 해시 (4바이트)
    
    ```cpp
    uint32_t hash = 2166136261u;
    for (byte : section_data) {
        hash ^= byte;
        hash *= 16777619u;
    }
    ```
    

### **PE32 시그니처 매칭 절차**

PE32 시그니처 비교는 **가벼운 비교 → 정밀 비교** 순서로 진행하여 불필요한 해시 연산을 최소화하도록 설계했습니다.

```
if (file_size_ 동일)
  → if (file_format_ 동일)
    → if (entry_point_ 동일)
      → if (entry_point_section_hash_ 동일)
        → match 성립
```

# 📌 악성코드 분류 모듈

## 🔸분류 모듈 구조

```mermaid
classDiagram
    class MalwareClassifier {
        -unordered_map~MalwareType,IMalwareDetectorPtr~ detectors_
        +Register(IMalwareDetectorPtr)
        +GetMalwareDetector(MalwareType) IMalwareDetectorPtr
        +Classify(ifstream&) MalwareTypePtr
    }

    class IMalwareDetector {
        <<interface>>
        +IsDetected(ifstream&) bool
        +GetMalwareType() MalwareType
    }

    class VirrRansomDetector {
        -FileFormatClassifierPtr classifier_
        +IsDetected(ifstream&) bool
        +GetMalwareType() MalwareType
        -IsFileHeaderMatched() bool
        -IsCodePattern1Matched() bool
        -IsSecondCallVirtualAlloc() bool
        -IsCodePattern2Matched() bool
        -TraceAndMatchPattern2() bool
        -MatchPattern2AtAddress() bool
    }

    class MalwareType {
        <<enumeration>>
        kVirrRansom
    }

    MalwareClassifier --> IMalwareDetector : manages
    IMalwareDetector <|.. VirrRansomDetector : implements
    IMalwareDetector --> MalwareType : returns
    VirrRansomDetector --> FileFormatClassifier : uses
    VirrRansomDetector --> PeParser : uses

```

## 🔸**VirrRansom 탐지 로직**

1. **PE32 파일 형식 확인**
    - `classifier_->Classify(file)`로 파일 포맷이 PE32인지 확인
2. **PE 헤더 파싱 및 파일 헤더 속성 검사**
    - PeHeader32::Parse(file)로 헤더 파싱
    - `IsFileHeaderMatched`: `characteristics == 0x010F` (PE 헤더의 Characteristics 필드 값으로 검사)
3. **엔트리포인트에서 패턴1 검사**
    - 엔트리포인트 오프셋에서 0x70 바이트 읽음
    - `IsCodePattern1Matched`: PUSH/CALL/RET 등 고유 명령어 시퀀스(와일드카드 포함) 매칭
    - PUSH 명령의 오퍼랜드가 특정 범위(0x8000~0xEE400)인지 추가 검사
4. **두 번째 CALL이 VirtualAlloc인지 확인**
    - 엔트리포인트 내 두 번째 CALL 명령의 도착지 추적
    - JMP DWORD PTR을 따라가서 IAT 엔트리 오프셋 획득
    - Import Table에서 VirtualAlloc의 IAT 오프셋과 비교
5. **세 번째 CALL 대상에서 XOR 복호화 루프(패턴2) 명령어 단위 검사**
    - 세 번째 CALL의 도착지에서 TraceAndMatchPattern2 실행
    - JMP 트레이싱 및 NOP 스킵