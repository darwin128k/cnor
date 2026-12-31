cmake_minimum_required(VERSION 3.10)
project(lh_bit_ops LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/bool lh_bool)
lh_require(core/numeric/fixed lh_numeric_fixed)
lh_require(math/bit lh_math_bit)

lh_part(lh_bit_ops src/lh/bit/ops/ops.c)
target_link_libraries(lh_bit_ops PUBLIC lh_bool lh_numeric_fixed PRIVATE lh_math_bit)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/bit/ops)
endif()
