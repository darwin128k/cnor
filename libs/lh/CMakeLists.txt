cmake_minimum_required(VERSION 3.10)
project(lh VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
if(MSVC AND MSVC_VERSION GREATER_EQUAL 1928)
    add_compile_options("$<$<COMPILE_LANGUAGE:C>:/std:c11>")
endif()

# A parent can supply target compiler flags without this library knowing it.
if(NOT DEFINED LH_COMPILE_OPTIONS)
    set(LH_COMPILE_OPTIONS "" CACHE STRING "Additional compile options for LH native libraries")
endif()
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    include(CTest)
    set(LH_PROJECT_TESTS ${BUILD_TESTING})
else()
    set(LH_PROJECT_TESTS ${LH_BUILD_TESTS})
endif()

function(lh_part name)
    add_library(${name} STATIC ${ARGN})
    target_include_directories(${name} PUBLIC "${PROJECT_SOURCE_DIR}/include")
    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${name} PRIVATE -ffreestanding -Wall -Wextra -Wpedantic -Werror)
    endif()
    target_compile_options(${name} PRIVATE ${LH_COMPILE_OPTIONS})
endfunction()
add_library(lh_headers INTERFACE)
target_include_directories(lh_headers INTERFACE "${PROJECT_SOURCE_DIR}/include")

add_subdirectory(src/lh/types)
add_subdirectory(src/lh/binary)
add_subdirectory(src/lh/checksum/crc32)
add_subdirectory(src/lh/memory/bytes)
add_subdirectory(src/lh/math)
add_subdirectory(src/lh/memory/view)
add_subdirectory(src/lh/text/utf8)
add_subdirectory(src/lh/text/utf16)
add_subdirectory(src/lh/text)
add_subdirectory(src/lh/pixel)
add_subdirectory(src/lh/elf32)

# Hosted fixture only; it is not selected by any production library.
add_library(lh_elf32_fixture STATIC EXCLUDE_FROM_ALL tests/src/lh/elf32/fixture.c)
target_include_directories(lh_elf32_fixture PUBLIC "${PROJECT_SOURCE_DIR}/tests/src/lh/elf32")
target_link_libraries(lh_elf32_fixture PUBLIC lh_types)

if(LH_PROJECT_TESTS)
    lh_part(lh_types_freestanding_probe tests/src/lh/types/freestanding.c
        tests/src/lh/numeric/fixed/limits.c tests/src/lh/size/limits.c
        tests/src/lh/address/limits.c)
    target_link_libraries(lh_types_freestanding_probe PRIVATE lh_types)
    if(MSVC)
        target_compile_options(lh_types_freestanding_probe PRIVATE /X)
    elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(lh_types_freestanding_probe PRIVATE -nostdinc)
    endif()
    add_executable(lh_types_tests tests/src/lh/types/test.c)
    target_link_libraries(lh_types_tests PRIVATE lh_types)
    foreach(case numeric size address boolean null)
        add_test(NAME types.${case} COMMAND lh_types_tests ${case})
    endforeach()
    include(CheckCSourceCompiles)
    set(CMAKE_REQUIRED_INCLUDES "${PROJECT_SOURCE_DIR}/include")
    check_c_source_compiles("
#ifndef LH_ABI_UINT8_TYPE
#define LH_ABI_UINT8_TYPE unsigned short
#endif
#include \"lh/numeric/fixed/types.h\"
int main(void) { return 0; }
" LH_TYPES_BAD_ABI_ACCEPTED)
    check_c_source_compiles("
#ifndef LH_ABI_UINT32_TYPE
#define LH_ABI_UINT32_TYPE signed int
#endif
#include \"lh/numeric/fixed/types.h\"
int main(void) { return 0; }
" LH_TYPES_BAD_SIGN_ACCEPTED)
    check_c_source_compiles("
#ifndef LH_INT8_BITS
#define LH_INT8_BITS 16u
#endif
#include \"lh/numeric/fixed/limits.h\"
int main(void) { return 0; }
" LH_FIXED_BAD_LIMIT_ACCEPTED)
    check_c_source_compiles("
#ifndef LH_ABI_SIZE_TYPE
#define LH_ABI_SIZE_TYPE signed int
#endif
#include \"lh/size/types.h\"
int main(void) { return 0; }
" LH_SIZE_BAD_ABI_ACCEPTED)
    check_c_source_compiles("
#ifndef LH_ABI_UINTPTR_TYPE
#define LH_ABI_UINTPTR_TYPE signed int
#endif
#include \"lh/address/types.h\"
int main(void) { return 0; }
" LH_ADDRESS_BAD_ABI_ACCEPTED)
    unset(CMAKE_REQUIRED_INCLUDES)
    if(LH_TYPES_BAD_ABI_ACCEPTED OR LH_TYPES_BAD_SIGN_ACCEPTED OR LH_FIXED_BAD_LIMIT_ACCEPTED
            OR LH_SIZE_BAD_ABI_ACCEPTED OR LH_ADDRESS_BAD_ABI_ACCEPTED)
        message(FATAL_ERROR "LH accepted an incompatible primitive ABI or limit")
    endif()
    add_executable(lh_binary_tests tests/src/lh/binary/test.c)
    target_link_libraries(lh_binary_tests PRIVATE lh_binary)
    foreach(case read_le read_be write_le write_be limits)
        add_test(NAME binary.${case} COMMAND lh_binary_tests ${case})
    endforeach()
    add_executable(lh_checksum_crc32_tests tests/src/lh/checksum/test.c)
    target_link_libraries(lh_checksum_crc32_tests PRIVATE lh_checksum_crc32)
    foreach(case vector empty incremental detects null)
        add_test(NAME checksum_crc32.${case} COMMAND lh_checksum_crc32_tests ${case})
    endforeach()
    add_executable(lh_memory_bytes_tests tests/src/lh/memory/test.c)
    target_link_libraries(lh_memory_bytes_tests PRIVATE lh_memory_bytes)
    foreach(case copy fill zero equal equal_edges empty)
        add_test(NAME memory_bytes.${case} COMMAND lh_memory_bytes_tests ${case})
    endforeach()
    add_executable(lh_memory_view_tests tests/src/lh/memory/view/test.c)
    target_link_libraries(lh_memory_view_tests PRIVATE lh_memory_view)
    foreach(case read write empty)
        add_test(NAME memory_view.${case} COMMAND lh_memory_view_tests ${case})
    endforeach()
    foreach(encoding utf8 utf16)
        add_executable(lh_text_${encoding}_tests tests/src/lh/text/${encoding}/test.c)
        target_link_libraries(lh_text_${encoding}_tests PRIVATE lh_text_${encoding})
        foreach(case vectors malformed bounds roundtrip)
            add_test(NAME text_${encoding}.${case} COMMAND lh_text_${encoding}_tests ${case})
        endforeach()
    endforeach()
    add_test(NAME text_utf16.transcode COMMAND lh_text_utf16_tests transcode)
    add_executable(lh_math_tests tests/src/lh/math/test.c)
    target_link_libraries(lh_math_tests PRIVATE lh_math)
    foreach(case range_size range_u64 add multiply multiply_u64 align align_u64 shift)
        add_test(NAME math.${case} COMMAND lh_math_tests ${case})
    endforeach()
    add_executable(lh_text_tests tests/src/lh/text/test.c)
    target_link_libraries(lh_text_tests PRIVATE lh_text)
    foreach(case terminated equal)
        add_test(NAME text.${case} COMMAND lh_text_tests ${case})
    endforeach()
    add_executable(lh_elf32_tests tests/src/lh/elf32/test.c)
    target_link_libraries(lh_elf32_tests PRIVATE lh_elf32 lh_elf32_fixture)
    foreach(case valid truncated machine magic encoding class table count sizes overflow writable_exec alignment congruence entry overlap unsupported)
        add_test(NAME elf32.${case} COMMAND lh_elf32_tests ${case})
    endforeach()
endif()
