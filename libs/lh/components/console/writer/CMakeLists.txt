cmake_minimum_required(VERSION 3.10)
project(lh_console_writer LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(types lh_types)

add_library(lh_console_writer INTERFACE)
target_include_directories(lh_console_writer INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(lh_console_writer INTERFACE lh_types)
