cmake_minimum_required(VERSION 3.10)
project(lh_size LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(compiler lh_compiler)
lh_require(base/type lh_base_type)

add_library(lh_size INTERFACE)
target_include_directories(lh_size INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(lh_size INTERFACE lh_compiler lh_base_type)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/size)
endif()
