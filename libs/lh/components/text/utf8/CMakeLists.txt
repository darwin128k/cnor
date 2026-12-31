cmake_minimum_required(VERSION 3.10)
project(lh_text_utf8 LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(types lh_types)
lh_require(text/unicode lh_text_unicode)

lh_part(lh_text_utf8 src/lh/text/utf8/utf8.c)
target_link_libraries(lh_text_utf8 PUBLIC lh_types)
target_link_libraries(lh_text_utf8 PRIVATE lh_text_unicode)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/text/utf8)
endif()
