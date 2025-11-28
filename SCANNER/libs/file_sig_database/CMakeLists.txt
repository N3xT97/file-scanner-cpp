add_library(file_sig_database_obj OBJECT
    file_sig_database.cpp
    file_sig_database_builder.cpp
)

target_compile_features(file_sig_database_obj PUBLIC
    cxx_std_11
)

target_include_directories(file_sig_database_obj PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(file_sig_database_obj PUBLIC
    file_sig_generator_obj
)
