cmake_minimum_required(VERSION 3.10)
project(lh_math_multiply LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core lh_core)

lh_part(lh_math_multiply src/lh/math/multiply/multiply.c)
target_link_libraries(lh_math_multiply PUBLIC lh_core)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/math/multiply)
endif()
