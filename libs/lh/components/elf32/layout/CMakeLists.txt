cmake_minimum_required(VERSION 3.10)
project(lh_elf32_layout LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(types lh_types)

add_library(lh_elf32_layout INTERFACE)
target_include_directories(lh_elf32_layout INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(lh_elf32_layout INTERFACE lh_types)
