cmake_minimum_required(VERSION 3.10)
project(lh_binary LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(types lh_types)

lh_part(lh_binary src/lh/binary/binary.c)
target_link_libraries(lh_binary PUBLIC lh_types)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/binary)
endif()
