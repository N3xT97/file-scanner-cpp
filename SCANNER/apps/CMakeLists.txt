# 명시적 링킹 버전 (LoadLibrary 사용)
add_executable(file_scanner
    main.cpp
)

target_compile_features(file_scanner PRIVATE
    cxx_std_11
)

set_target_properties(file_scanner PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
