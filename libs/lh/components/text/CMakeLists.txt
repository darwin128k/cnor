cmake_minimum_required(VERSION 3.10)
project(lh_text LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(core lh_core)

lh_part(lh_text src/lh/text/text.c)
target_link_libraries(lh_text PUBLIC lh_core)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/text)
endif()
