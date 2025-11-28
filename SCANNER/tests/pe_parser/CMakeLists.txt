add_executable(test_pe_parser
    test_pe_parser.cpp
    $<TARGET_OBJECTS:pe_parser_obj>
)

target_link_libraries(test_pe_parser PRIVATE
    GTest::gtest_main
    pe_parser_obj
)

target_compile_features(test_pe_parser PRIVATE
    cxx_std_11
)

gtest_discover_tests(test_pe_parser
    TEST_PREFIX pe_parser:
    DISCOVERY_MODE PRE_TEST
)

get_property(_tests DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} PROPERTY TESTS)

foreach(t ${_tests})
    set_tests_properties(${t} PROPERTIES LABELS pe_parser)
endforeach()
