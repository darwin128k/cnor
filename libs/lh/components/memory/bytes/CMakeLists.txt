cmake_minimum_required(VERSION 3.10)
project(lh_memory_bytes LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(types lh_types)

lh_part(lh_memory_bytes src/lh/memory/bytes/bytes.c)
target_link_libraries(lh_memory_bytes PUBLIC lh_types)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/memory/bytes)
endif()
