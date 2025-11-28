cmake_minimum_required(VERSION 3.14)

project(file_scanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OBJECT 라이브러리들 (테스트용)
add_subdirectory(libs/file_format_classifier)
add_subdirectory(libs/file_sig_generator)
add_subdirectory(libs/file_sig_database)
add_subdirectory(libs/file_scanner)
add_subdirectory(libs/malware_classifier)
add_subdirectory(libs/pe_parser)

# SHARED 라이브러리 (DLL)
add_subdirectory(libs)

add_subdirectory(apps)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
    add_subdirectory(tests)
endif()