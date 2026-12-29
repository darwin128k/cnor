cmake_minimum_required(VERSION 3.10)

if(NOT CNOR_CLANG_FORMAT)
    unset(CNOR_CLANG_FORMAT)
    unset(CNOR_CLANG_FORMAT CACHE)
    find_program(CNOR_CLANG_FORMAT NAMES clang-format-19 clang-format)
endif()
if(NOT CNOR_CLANG_FORMAT)
    message(FATAL_ERROR "Install clang-format 19.1.7 or supply CNOR_CLANG_FORMAT")
endif()
execute_process(COMMAND "${CNOR_CLANG_FORMAT}" --version
    RESULT_VARIABLE result OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE)
if(NOT result STREQUAL "0" OR NOT version MATCHES "clang-format version 19\\.1\\.7([^0-9]|$)")
    message(FATAL_ERROR "Required clang-format version is 19.1.7; got ${version}")
endif()

get_filename_component(root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(sources)
foreach(part include src tests adapters targets)
    file(GLOB_RECURSE part_sources LIST_DIRECTORIES false
        "${root}/${part}/*.c" "${root}/${part}/*.h")
    list(APPEND sources ${part_sources})
endforeach()
execute_process(COMMAND "${CNOR_CLANG_FORMAT}" --dry-run --Werror ${sources}
    RESULT_VARIABLE result)
if(NOT result STREQUAL "0")
    message(FATAL_ERROR "CNOR formatting check failed")
endif()
message(STATUS "CNOR formatting check passed: ${version}")
