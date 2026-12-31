cmake_minimum_required(VERSION 3.10)
project(lh_text_unicode LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()

add_library(lh_text_unicode INTERFACE)
target_include_directories(lh_text_unicode INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/text/unicode)
endif()
