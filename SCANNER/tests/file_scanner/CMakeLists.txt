add_executable(test_file_scanner
    test_file_scanner.cpp
    $<TARGET_OBJECTS:file_scanner_obj>
    $<TARGET_OBJECTS:file_sig_generator_obj>
    $<TARGET_OBJECTS:file_sig_database_obj>
    $<TARGET_OBJECTS:file_format_classifier_obj>
    $<TARGET_OBJECTS:pe_parser_obj>
)

target_link_libraries(test_file_scanner PRIVATE
    GTest::gtest_main
    file_sig_generator_obj
    file_sig_database_obj
    file_scanner_obj
    file_format_classifier_obj
)

target_compile_features(test_file_scanner PRIVATE
    cxx_std_11
)

gtest_discover_tests(test_file_scanner
    TEST_PREFIX file_scanner:
    DISCOVERY_MODE PRE_TEST
)

get_property(_tests DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} PROPERTY TESTS)

foreach(t ${_tests})
    set_tests_properties(${t} PROPERTIES LABELS file_scanner)
endforeach()