add_library(file_format_classifier_obj OBJECT
    file_format.cpp
    file_format_classifier_builder.cpp
    file_format_classifier.cpp
    pe_format_detector.cpp
    pe32_format_detector.cpp
    pe64_format_detector.cpp
)

target_compile_features(file_format_classifier_obj PUBLIC
    cxx_std_11
)

target_include_directories(file_format_classifier_obj PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(file_format_classifier_obj PUBLIC
    pe_parser_obj
)