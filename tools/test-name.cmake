# The test that a board runner has to select, in the variable name. It comes from
# the environment variable CNOR_TEST_NAME, because CTest passes no arguments on.
set(name "$ENV{CNOR_TEST_NAME}")
if(NOT name STREQUAL "" AND NOT name MATCHES "^[A-Za-z0-9_.*-]+$")
    message(FATAL_ERROR "CNOR_TEST_NAME is not a test name or a pattern: ${name}")
endif()
