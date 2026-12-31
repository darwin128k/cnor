cmake_minimum_required(VERSION 3.10)
project(lh_base_type LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(compiler lh_compiler)

add_library(lh_base_type INTERFACE)
target_include_directories(lh_base_type INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(lh_base_type INTERFACE lh_compiler)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/base/type)
endif()
