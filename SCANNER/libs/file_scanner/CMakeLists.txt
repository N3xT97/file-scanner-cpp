add_library(file_scanner_obj OBJECT
    file_scanner.cpp
    file_scanner_builder.cpp
)

target_compile_features(file_scanner_obj PUBLIC
    cxx_std_11
)

target_include_directories(file_scanner_obj PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(file_scanner_obj PUBLIC
    malware_classifier_obj
    file_sig_database_obj
    file_sig_generator_obj
)