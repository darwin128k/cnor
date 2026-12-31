# Hosted fixture only; it is not selected by any production library.
add_library(lh_elf32_fixture STATIC EXCLUDE_FROM_ALL fixture.c)
target_include_directories(lh_elf32_fixture PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(lh_elf32_fixture PUBLIC lh_types lh_elf32_layout)

if(LH_PROJECT_TESTS)
    add_executable(lh_elf32_tests test.c)
    target_link_libraries(lh_elf32_tests PRIVATE lh_elf32 lh_elf32_fixture)
    foreach(case valid truncated machine magic encoding class table count sizes overflow writable_exec alignment congruence entry overlap unsupported)
        add_test(NAME elf32.${case} COMMAND lh_elf32_tests ${case})
    endforeach()
endif()
