# Hosted fixture only; it is not selected by any production library.
add_library(cnor_elf32_fixture STATIC EXCLUDE_FROM_ALL fixture.c)
target_include_directories(cnor_elf32_fixture PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(cnor_elf32_fixture PUBLIC cnor_core_headers)

if(CNOR_PROJECT_TESTS)
    add_executable(cnor_elf32_tests test.c)
    target_link_libraries(cnor_elf32_tests PRIVATE cnor_elf32 cnor_elf32_fixture)
    foreach(case valid truncated machine magic encoding class table count sizes overflow writable_exec alignment congruence entry overlap unsupported)
        add_test(NAME elf32.${case} COMMAND cnor_elf32_tests ${case})
    endforeach()
endif()
