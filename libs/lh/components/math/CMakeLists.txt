cmake_minimum_required(VERSION 3.10)
project(lh_math LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(base lh_base)
lh_require(math/pow2 lh_math_pow2)

lh_part(lh_math src/lh/math/math.c)
target_link_libraries(lh_math PUBLIC lh_base)
target_link_libraries(lh_math PRIVATE lh_math_pow2)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/math)
endif()
