add_library(pe_parser_obj OBJECT
    dos_header.cpp
    file_header.cpp
    optional_header32.cpp
    nt_header32.cpp
    pe_header32.cpp
    section_headers.cpp
    section_header.cpp
    data_directories.cpp
    data_directory.cpp
    addr_resolver.cpp
    import_directory.cpp
    import_directories.cpp
)

target_compile_features(pe_parser_obj PUBLIC
    cxx_std_11
)

target_include_directories(pe_parser_obj PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
