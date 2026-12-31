cmake_minimum_required(VERSION 3.10)
project(lh_compiler LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()

add_library(lh_compiler INTERFACE)
target_include_directories(lh_compiler INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/compiler)
endif()
