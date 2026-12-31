lh_part(lh_types_freestanding_probe freestanding.c
    ../numeric/fixed/limits.c ../size/limits.c
    ../address/limits.c)
target_link_libraries(lh_types_freestanding_probe PRIVATE lh_base)
if(MSVC)
    target_compile_options(lh_types_freestanding_probe PRIVATE /X)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lh_types_freestanding_probe PRIVATE -nostdinc)
endif()
add_executable(lh_types_tests test.c)
target_link_libraries(lh_types_tests PRIVATE lh_base)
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
check_c_source_compiles("
#ifndef LH_POINTER_BITS
#define LH_POINTER_BITS 1u
#endif
#include \"lh/address/width.h\"
int main(void) { return 0; }
" LH_POINTER_BAD_WIDTH_ACCEPTED)
check_c_source_compiles("
#ifndef LH_POINTER_ACTUAL_BITS
#define LH_POINTER_ACTUAL_BITS 1u
#endif
#include \"lh/address/width.h\"
int main(void) { return 0; }
" LH_POINTER_FORGED_ACTUAL_ACCEPTED)
unset(CMAKE_REQUIRED_INCLUDES)
if(LH_TYPES_BAD_ABI_ACCEPTED OR LH_TYPES_BAD_SIGN_ACCEPTED OR LH_FIXED_BAD_LIMIT_ACCEPTED
        OR LH_SIZE_BAD_ABI_ACCEPTED OR LH_ADDRESS_BAD_ABI_ACCEPTED
        OR LH_POINTER_BAD_WIDTH_ACCEPTED OR LH_POINTER_FORGED_ACTUAL_ACCEPTED)
    message(FATAL_ERROR "LH accepted an incompatible primitive ABI or limit")
endif()
