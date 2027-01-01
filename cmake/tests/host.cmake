# Test programs of the host. The names of the cases are not repeated here: the built
# program lists them (discover.cmake). Every case runs in a process of its own.
function(cnor_test_host_require)
    if(TARGET cnor_test)
        return()
    endif()
    add_library(cnor_test STATIC EXCLUDE_FROM_ALL "${CNOR_REPO_ROOT}/tests/src/cnor/test/main.c")
    target_include_directories(cnor_test PUBLIC "${CNOR_REPO_ROOT}/tests/include")
    target_link_libraries(cnor_test PUBLIC lh_test)
endfunction()

function(cnor_test_host_add name sources libraries)
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE cnor_test ${libraries})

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
