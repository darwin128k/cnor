cmake_minimum_required(VERSION 3.10)
project(lh_math_pow2 LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(base lh_base)
lh_require(math/bit lh_math_bit)

lh_part(lh_math_pow2 src/lh/math/pow2/pow2.c)
target_link_libraries(lh_math_pow2 PUBLIC lh_base PRIVATE lh_math_bit)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/math/pow2)
endif()
