cmake_minimum_required(VERSION 3.10)
project(lh_math_bit LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()

add_library(lh_math_bit INTERFACE)
target_include_directories(lh_math_bit INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/math/bit)
endif()
