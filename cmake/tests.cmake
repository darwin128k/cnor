# Hosted tests on lh_test, the test library of LH.
#
#   cnor_add_tests(<name> SOURCES <files...> LIBRARIES <targets...> [MEMORY <MiB>])
#
# builds one test program and registers each of its cases with CTest. The names
# are not repeated here: the built program lists them (cmake/tests/discover.cmake).
# Every case runs in a process of its own.
#
# In a native build (CNOR_NATIVE_TESTS) the same call makes an image for the board
# and registers one test that runs all its cases there. The board supplies the
# target cnor_test_machine: a library with its startup code that fills
# cnor_test_machine_t, the link options of an image as its interface, and the
# property CNOR_TEST_RUNNER with a CMake script that runs the image CNOR_ELF.
# A program that needs files of the host, or that replaces the register access
# of a board by its own, is not declared in such a build.
#
# MEMORY names a static need that a small board cannot meet. Such a board sets
# CNOR_TEST_MEMORY, and CTest shows the program there as disabled, not as passed.

# The entry point shared by all test programs.
function(cnor_require_test)
    if(NOT TARGET cnor_test)
        if(CNOR_NATIVE_TESTS)
            add_library(cnor_test STATIC EXCLUDE_FROM_ALL
                "${CNOR_REPO_ROOT}/tests/src/cnor/test/machine.c"
                "${CNOR_REPO_ROOT}/tests/native/src/string.c")
            target_include_directories(cnor_test PUBLIC "${CNOR_REPO_ROOT}/tests/native/include")
            target_compile_options(cnor_test PUBLIC ${CNOR_X86_C_FLAGS} ${CNOR_ARM_C_FLAGS})
            target_link_libraries(cnor_test PUBLIC cnor_core_headers)
        else()
            add_library(cnor_test STATIC EXCLUDE_FROM_ALL
                "${CNOR_REPO_ROOT}/tests/src/cnor/test/main.c")
        endif()
        target_include_directories(cnor_test PUBLIC "${CNOR_REPO_ROOT}/tests/include")
        target_link_libraries(cnor_test PUBLIC lh_test)
    endif()
endfunction()

function(cnor_add_tests name)
    cmake_parse_arguments(TESTS "" "MEMORY" "SOURCES;LIBRARIES" ${ARGN})
    if(CNOR_NATIVE_TESTS AND TESTS_MEMORY AND CNOR_TEST_MEMORY AND
            TESTS_MEMORY GREATER CNOR_TEST_MEMORY)
        add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" -E false)
        set_tests_properties(${name} PROPERTIES DISABLED TRUE)
        return()
    endif()
    cnor_require_test()
    add_executable(${name} ${TESTS_SOURCES})
    if(CNOR_NATIVE_TESTS)
        set_target_properties(${name} PROPERTIES SUFFIX ".elf")
        target_link_libraries(${name} PRIVATE ${TESTS_LIBRARIES} cnor_test_machine)
        add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" "-DCNOR_ELF=$<TARGET_FILE:${name}>"
            -P "$<TARGET_PROPERTY:cnor_test_machine,CNOR_TEST_RUNNER>")
        return()
    endif()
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
