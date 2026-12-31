cmake_minimum_required(VERSION 3.10)
project(lh_memory_view LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core lh_core)
lh_require(math/range lh_math_range)

lh_part(lh_memory_view src/lh/memory/view/view.c)
target_link_libraries(lh_memory_view PRIVATE lh_math_range)
target_link_libraries(lh_memory_view PUBLIC lh_core)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/memory/view)
endif()
