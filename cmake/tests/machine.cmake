# Test images for a board without an operating system. The parts are separate:
#
#   cnor_test_string          string.h and the compiler options of an image
#   cnor_test_machine_run     run the list and finish with the result
#   cnor_test_machine_name    find the chosen test in a command line
#   cnor_test_machine_fault   explain a run that an exception stopped
#
# The board composes those it needs in the target cnor_test_machine. That is a library
# with its startup code that fills cnor_test_machine_t, with the link options of an
# image as its interface and the property CNOR_TEST_RUNNER, a CMake script that runs
# the image CNOR_ELF.
#
# MEMORY names a static need that a small board cannot meet. Such a board sets
# CNOR_TEST_MEMORY, and CTest shows the program there as disabled, not as passed.
function(cnor_test_machine_require)
    if(TARGET cnor_test_string)
        return()
    endif()
    add_library(cnor_test_string STATIC EXCLUDE_FROM_ALL
        "${CNOR_REPO_ROOT}/tests/native/src/string.c")
    target_include_directories(cnor_test_string PUBLIC "${CNOR_REPO_ROOT}/tests/native/include")
    target_compile_options(cnor_test_string PUBLIC ${CNOR_X86_C_FLAGS} ${CNOR_ARM_C_FLAGS})
    target_link_libraries(cnor_test_string PUBLIC lh_core)
    foreach(part run name fault)
        add_library(cnor_test_machine_${part} STATIC EXCLUDE_FROM_ALL
            "${CNOR_REPO_ROOT}/tests/src/cnor/test/machine/${part}.c")
        target_include_directories(cnor_test_machine_${part} PUBLIC "${CNOR_REPO_ROOT}/tests/include")
        target_link_libraries(cnor_test_machine_${part} PUBLIC cnor_core_headers cnor_test_string)
    endforeach()
    target_link_libraries(cnor_test_machine_run PUBLIC lh_test)
endfunction()

function(cnor_test_machine_add name sources libraries memory)
    if(memory AND CNOR_TEST_MEMORY AND memory GREATER CNOR_TEST_MEMORY)
        add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" -E false)
        set_tests_properties(${name} PROPERTIES DISABLED TRUE)
        return()
    endif()
    add_executable(${name} ${sources})
    set_target_properties(${name} PROPERTIES SUFFIX ".elf")
    target_link_libraries(${name} PRIVATE ${libraries} cnor_test_machine)
    add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" "-DCNOR_ELF=$<TARGET_FILE:${name}>"
        -P "$<TARGET_PROPERTY:cnor_test_machine,CNOR_TEST_RUNNER>")
endfunction()
