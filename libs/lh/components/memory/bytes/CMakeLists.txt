cmake_minimum_required(VERSION 3.10)
project(lh_memory_bytes LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/bool lh_bool)
lh_require(core/size lh_size)
lh_require(core/numeric/fixed lh_numeric_fixed)

lh_part(lh_memory_bytes src/lh/memory/bytes/bytes.c)
target_link_libraries(lh_memory_bytes PUBLIC lh_bool lh_size lh_numeric_fixed)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/memory/bytes)
endif()
