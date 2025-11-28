# SHARED 라이브러리 생성 (OBJECT 라이브러리 재사용)
add_library(filecore SHARED
    $<TARGET_OBJECTS:file_format_classifier_obj>
    $<TARGET_OBJECTS:file_sig_generator_obj>
    $<TARGET_OBJECTS:file_sig_database_obj>
    $<TARGET_OBJECTS:file_scanner_obj>
    $<TARGET_OBJECTS:malware_classifier_obj>
    $<TARGET_OBJECTS:pe_parser_obj>

    # C API wrapper
    filecore_api.cpp
)

# DLL export 정의
target_compile_definitions(filecore PRIVATE FILECORE_EXPORTS)

target_compile_features(filecore PRIVATE
    cxx_std_11
)

# filecore_api.cpp를 위한 include 경로만 추가
target_include_directories(filecore PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/file_format_classifier
    ${CMAKE_CURRENT_SOURCE_DIR}/file_scanner
    ${CMAKE_CURRENT_SOURCE_DIR}/file_sig_generator
    ${CMAKE_CURRENT_SOURCE_DIR}/file_sig_database
    ${CMAKE_CURRENT_SOURCE_DIR}/malware_classifier
    ${CMAKE_CURRENT_SOURCE_DIR}/pe_parser
)

# 출력 디렉토리 및 DLL 이름 설정
set_target_properties(filecore PROPERTIES
    OUTPUT_NAME "filecore"
    PREFIX ""
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)
