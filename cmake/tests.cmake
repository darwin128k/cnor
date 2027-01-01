# Tests on lh_test, the test library of LH.
#
#   cnor_add_tests(<name> SOURCES <files...> LIBRARIES <targets...> [MEMORY <MiB>])
#
# declares one test program. Where it runs is decided here and nowhere else:
#
#   tests/host.cmake      a program of this system, each case a CTest test
#   tests/machine.cmake   an image for a board, the whole program a CTest test
#
# Each of them provides cnor_test_<place>_require, which defines its libraries once,
# and cnor_test_<place>_add, which builds and registers one program.
# A program that needs files of the host, or that replaces the register access
# of a board by its own, is not declared when CNOR_NATIVE_TESTS is set.
include("${CMAKE_CURRENT_LIST_DIR}/tests/host.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/tests/machine.cmake")

# The libraries of the chosen place, for a target that is not a test program itself.
function(cnor_require_test)
    if(CNOR_NATIVE_TESTS)
        cnor_test_machine_require()
    else()
        cnor_test_host_require()
    endif()
endfunction()

function(cnor_add_tests name)
    cmake_parse_arguments(TESTS "" "MEMORY" "SOURCES;LIBRARIES" ${ARGN})
    cnor_require_test()
    if(CNOR_NATIVE_TESTS)
        cnor_test_machine_add(${name} "${TESTS_SOURCES}" "${TESTS_LIBRARIES}" "${TESTS_MEMORY}")
    else()
        cnor_test_host_add(${name} "${TESTS_SOURCES}" "${TESTS_LIBRARIES}")
    endif()
endfunction()
