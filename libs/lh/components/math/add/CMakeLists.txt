cmake_minimum_required(VERSION 3.10)
project(lh_math_add LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(base lh_base)

lh_part(lh_math_add src/lh/math/add/add.c)
target_link_libraries(lh_math_add PUBLIC lh_base)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/math/add)
endif()
