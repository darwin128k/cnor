# Hosted fixture only; it is not selected by any production library.
add_library(cnor_elf32_fixture STATIC EXCLUDE_FROM_ALL fixture.c)
target_include_directories(cnor_elf32_fixture PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(cnor_elf32_fixture PUBLIC cnor_core_headers)
if(CNOR_NATIVE_TESTS)
    # The string functions and compiler options of the board.
    cnor_require_test()
    target_link_libraries(cnor_elf32_fixture PUBLIC cnor_test_string)
endif()

if(CNOR_PROJECT_TESTS)
    cnor_add_tests(cnor_elf32_tests
        SOURCES test.c
        LIBRARIES cnor_elf32 cnor_elf32_fixture)
endif()
