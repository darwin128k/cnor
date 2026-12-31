cmake_minimum_required(VERSION 3.10)
project(lh_str LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/bool lh_bool)
lh_require(core/size lh_size)

lh_part(lh_str src/lh/str/str.c)
target_link_libraries(lh_str PUBLIC lh_bool lh_size)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/str)
endif()
