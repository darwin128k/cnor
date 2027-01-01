# Hosted tests on lh_test, the test library of LH.
#
#   cnor_add_tests(<name> SOURCES <files...> LIBRARIES <targets...>)
#
# builds one test program and registers each of its cases with CTest. The names
# are not repeated here: the built program lists them (cmake/tests/discover.cmake).
# Every case runs in a process of its own.

# The entry point shared by all test programs.
function(cnor_require_test)
    if(NOT TARGET cnor_test)
        add_library(cnor_test STATIC EXCLUDE_FROM_ALL "${CNOR_REPO_ROOT}/tests/src/cnor/test/main.c")
        target_include_directories(cnor_test PUBLIC "${CNOR_REPO_ROOT}/tests/include")
        target_link_libraries(cnor_test PUBLIC lh_test)
    endif()
endfunction()

function(cnor_add_tests name)
    cmake_parse_arguments(TESTS "" "" "SOURCES;LIBRARIES" ${ARGN})
    cnor_require_test()
    add_executable(${name} ${TESTS_SOURCES})
    target_link_libraries(${name} PRIVATE cnor_test ${TESTS_LIBRARIES})

    # A generator with several configurations builds several programs.
    set(base "${CMAKE_CURRENT_BINARY_DIR}/${name}")
    get_property(several GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
    if(several)
        set(cases "${base}-$<CONFIG>.cases.cmake")
        set(chosen "${base}-\${CTEST_CONFIGURATION_TYPE}.cases.cmake")
    else()
        set(cases "${base}.cases.cmake")
        set(chosen "${cases}")
    endif()
    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:${name}>" "-DOUTPUT=${cases}"
            -P "${CNOR_REPO_ROOT}/cmake/tests/discover.cmake"
        VERBATIM)
    # A program that was not built is a failed test, not a missing one.
    file(WRITE "${base}.tests.cmake"
        "if(EXISTS \"${chosen}\")\n    include(\"${chosen}\")\nelse()\n"
        "    add_test(${name}_NOT_BUILT ${name}_NOT_BUILT)\nendif()\n")
    set_property(DIRECTORY APPEND PROPERTY TEST_INCLUDE_FILES "${base}.tests.cmake")
endfunction()
