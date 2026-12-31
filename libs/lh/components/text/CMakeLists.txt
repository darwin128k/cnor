cmake_minimum_required(VERSION 3.10)
project(lh_text LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/bool lh_bool)
lh_require(core/size lh_size)

lh_part(lh_text src/lh/text/text.c)
target_link_libraries(lh_text PUBLIC lh_bool lh_size)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/text)
endif()
