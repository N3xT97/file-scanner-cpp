add_library(file_sig_generator_obj OBJECT
    file_sig_generator.cpp
    file_sig_generator_builder.cpp
    file_sig_extractor_interface.cpp
    pe32_sig_extractor.cpp
    pe32_sig.cpp
)

target_compile_features(file_sig_generator_obj PUBLIC
    cxx_std_11
)

target_include_directories(file_sig_generator_obj PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(file_sig_generator_obj PUBLIC
    file_format_classifier_obj
)