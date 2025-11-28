#include <windows.h>

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

typedef void* (*CreateClassifierFunc)();
typedef void* (*CreateGeneratorFunc)(void*);
typedef void* (*CreateDatabaseFunc)(void*, void*, const char*);
typedef void* (*CreateScannerFunc)(void*, void*);
typedef void* (*ScanDirectoryFunc)(void*, const char*);
typedef void* (*ScanFileFunc)(void*, const char*);
typedef size_t (*GetResultCountFunc)(void*);
typedef const char* (*GetResultPathFunc)(void*, size_t);
typedef const char* (*GetResultSigFunc)(void*, size_t);
typedef size_t (*GetDatabaseCountFunc)(void*);
typedef void (*FreeResultsFunc)(void*);

// 스캔 결과를 저장할 구조체
struct ScanResult {
  std::string path;
  std::string signature;
};

// 결과 컨테이너
class ThreadSafeResults {
 private:
  std::vector<ScanResult> results_;
  std::mutex mutex_;
  std::atomic<size_t> processed_count_;
  std::atomic<size_t> matched_count_;

 public:
  ThreadSafeResults() : processed_count_(0), matched_count_(0) {}

  void AddResult(const std::string& path, const std::string& sig) {
    std::lock_guard<std::mutex> lock(mutex_);
    results_.push_back({path, sig});
    matched_count_++;
  }

  void IncrementProcessed() { processed_count_++; }

  size_t GetProcessedCount() const { return processed_count_; }
  size_t GetMatchedCount() const { return matched_count_; }

  const std::vector<ScanResult>& GetResults() const { return results_; }
};

// 파일 큐를 관리하는 클래스
class FileQueue {
 public:
  void Push(const std::string& file) {
    std::lock_guard<std::mutex> lock(mutex_);
    files_.push(file);
    cv_.notify_one();
  }

  bool Pop(std::string& file) {
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this] { return !files_.empty() || done_; });

    if (files_.empty()) return false;

    file = files_.front();
    files_.pop();
    return true;
  }

  void SetDone() {
    std::lock_guard<std::mutex> lock(mutex_);
    done_ = true;
    cv_.notify_all();
  }

  size_t Size() {
    std::lock_guard<std::mutex> lock(mutex_);
    return files_.size();
  }

 private:
  std::queue<std::string> files_;
  std::mutex mutex_;
  std::condition_variable cv_;
  bool done_ = false;
};

void PrintUsage(const char* program_name) {
  std::cout << "Usage: " << program_name
            << " <database_dir> <scan_target> [num_threads]\n";
  std::cout << "  database_dir: 시그니처 데이터베이스를 구축할 디렉토리\n";
  std::cout << "  scan_target: 스캔할 파일 또는 디렉토리 경로\n";
  std::cout << "  num_threads: 스캔에 사용할 스레드 수 (기본값: 2)\n";
  std::cout << "\nExample:\n";
  std::cout << "  " << program_name
            << " E:\\malware_samples C:\\Windows\\System32 8\n";
}

// 디렉토리 탐색 함수
void CollectFiles(const std::string& dir_path, FileQueue& file_queue) {
  WIN32_FIND_DATAA find_data;
  std::string search_path = dir_path + "\\*";
  HANDLE h_find = FindFirstFileA(search_path.c_str(), &find_data);

  if (h_find == INVALID_HANDLE_VALUE) return;

  do {
    std::string filename = find_data.cFileName;
    if (filename == "." || filename == "..") continue;

    std::string full_path = dir_path + "\\" + filename;
    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      CollectFiles(full_path, file_queue);
    } else {
      file_queue.Push(full_path);
    }
  } while (FindNextFileA(h_find, &find_data));
  FindClose(h_find);
}

// 워커 스레드 함수
void WorkerThread(int thread_id, FileQueue& file_queue,
                  ThreadSafeResults& results, void* scanner,
                  ScanFileFunc ScanFile, GetResultCountFunc GetResultCount,
                  GetResultPathFunc GetResultPath,
                  GetResultSigFunc GetResultSig, FreeResultsFunc FreeResults) {
  std::string file_path;

  while (file_queue.Pop(file_path)) {
    void* file_results = ScanFile(scanner, file_path.c_str());
    results.IncrementProcessed();
    if (!file_results) continue;

    size_t count = GetResultCount(file_results);
    if (count <= 0) continue;

    for (size_t i = 0; i < count; ++i) {
      const char* path = GetResultPath(file_results, i);
      const char* sig = GetResultSig(file_results, i);
      results.AddResult(path, sig);
    }

    FreeResults(file_results);
  }
}

int main(int argc, char* argv[]) {
  if (argc < 3 || argc > 4) {
    PrintUsage(argv[0]);
    return 1;
  }

  std::string database_dir = argv[1];
  std::string scan_target = argv[2];
  int num_threads = (argc == 4) ? std::atoi(argv[3]) : 2;

  if (num_threads < 2 || num_threads > 8) {
    std::cerr << "[ERROR] 스레드 수는 2 이상 8 이하 이어야 합니다.\n";
    return 1;
  }

  std::cout << "[*] 사용할 스레드 수: " << num_threads << "\n";

  // DLL 로드
  std::cout << "[*] filecore.dll 로드 중...\n";
  HMODULE hDll = LoadLibraryA("filecore.dll");
  if (!hDll) {
    std::cerr << "[ERROR] filecore.dll 로드 실패 (Error: " << GetLastError()
              << ")\n";
    return 1;
  }

  // 함수 포인터 가져오기
  auto CreateClassifier =
      (CreateClassifierFunc)GetProcAddress(hDll, "CreateClassifier");
  auto CreateGenerator =
      (CreateGeneratorFunc)GetProcAddress(hDll, "CreateGenerator");
  auto CreateDatabase =
      (CreateDatabaseFunc)GetProcAddress(hDll, "CreateDatabase");
  auto CreateScanner = (CreateScannerFunc)GetProcAddress(hDll, "CreateScanner");
  auto ScanFile = (ScanFileFunc)GetProcAddress(hDll, "ScanFile");
  auto GetResultCount =
      (GetResultCountFunc)GetProcAddress(hDll, "GetResultCount");
  auto GetResultPath = (GetResultPathFunc)GetProcAddress(hDll, "GetResultPath");
  auto GetResultSig = (GetResultSigFunc)GetProcAddress(hDll, "GetResultSig");
  auto GetDatabaseCount =
      (GetDatabaseCountFunc)GetProcAddress(hDll, "GetDatabaseCount");
  auto FreeResults = (FreeResultsFunc)GetProcAddress(hDll, "FreeResults");

  if (!CreateClassifier || !CreateGenerator || !CreateDatabase ||
      !CreateScanner || !ScanFile || !GetResultCount || !GetResultPath ||
      !GetResultSig || !GetDatabaseCount || !FreeResults) {
    std::cerr << "[ERROR] DLL 함수 포인터 가져오기 실패\n";
    FreeLibrary(hDll);
    return 1;
  }

  std::cout << "[*] DLL 로드 성공\n";

  // 분류기 생성
  std::cout << "[*] 파일 포맷 분류기 초기화 중...\n";
  void* classifier = CreateClassifier();
  if (!classifier) {
    std::cerr << "[ERROR] 파일 포맷 분류기 초기화 실패\n";
    FreeLibrary(hDll);
    return 1;
  }

  // 생성기 생성
  std::cout << "[*] 시그니처 생성기 초기화 중...\n";
  void* generator = CreateGenerator(classifier);
  if (!generator) {
    std::cerr << "[ERROR] 시그니처 생성기 초기화 실패\n";
    FreeLibrary(hDll);
    return 1;
  }

  // 데이터베이스 생성
  std::cout << "[*] 시그니처 데이터베이스 구축 중...\n";
  std::cout << "[*] 데이터베이스 디렉토리: " << database_dir << "\n";
  void* database = CreateDatabase(classifier, generator, database_dir.c_str());
  if (!database) {
    std::cerr << "[ERROR] 데이터베이스 구축 실패\n";
    FreeLibrary(hDll);
    return 1;
  }

  size_t sig_count = GetDatabaseCount(database);
  std::cout << "[*] 데이터베이스에 등록된 시그니처 수: " << sig_count << "\n";

  if (sig_count == 0) {
    std::cerr << "[WARNING] 데이터베이스가 비어있습니다.\n";
    FreeLibrary(hDll);
    return 1;
  }

  // 스캐너 생성 (내부에서 malware classifier 초기화)
  std::cout << "[*] 스캐너 초기화 중...\n";
  void* scanner = CreateScanner(generator, database);
  if (!scanner) {
    std::cerr << "[ERROR] 스캐너 초기화 실패\n";
    FreeLibrary(hDll);
    return 1;
  }

  // 파일 수집
  std::cout << "[*] 파일 수집 중: " << scan_target << "\n";
  FileQueue file_queue;
  std::thread collector_thread([&]() {
    CollectFiles(scan_target, file_queue);
    file_queue.SetDone();
  });

  // 워커 스레드 생성
  std::cout << "[*] " << num_threads << "개의 워커 스레드 시작...\n";
  std::cout << "========================================\n";

  ThreadSafeResults results;
  std::vector<std::thread> workers;

  auto start_time = std::chrono::high_resolution_clock::now();

  for (int i = 0; i < num_threads; ++i) {
    workers.emplace_back(WorkerThread, i, std::ref(file_queue),
                         std::ref(results), scanner, ScanFile, GetResultCount,
                         GetResultPath, GetResultSig, FreeResults);
  }

  // 수집 스레드 대기
  collector_thread.join();

  // 모든 워커 스레드 대기
  for (auto& worker : workers) {
    worker.join();
  }

  auto end_time = std::chrono::high_resolution_clock::now();
  auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
                      end_time - start_time)
                      .count();

  std::cout << "========================================\n";
  std::cout << "[*] 스캔 완료\n";
  std::cout << "[*] 처리된 파일 수: " << results.GetProcessedCount() << "\n";
  std::cout << "[*] 발견된 파일 수: " << results.GetMatchedCount() << "\n";
  std::cout << "[*] 소요 시간: " << duration << " ms\n\n";

  if (results.GetMatchedCount() == 0) {
    std::cout
        << "[INFO] 매칭되는 시그니처를 가진 파일이 발견되지 않았습니다.\n";
  } else {
    std::cout << "[발견된 파일 목록]\n";
    const auto& matched_files = results.GetResults();
    for (size_t i = 0; i < matched_files.size(); ++i) {
      std::cout << "[" << (i + 1) << "] " << matched_files[i].path << "\n";
      std::cout << "    시그니처: " << matched_files[i].signature << "\n";
    }
  }

  // 리소스 정리
  FreeLibrary(hDll);

  return 0;
}
