cmake_minimum_required(VERSION 3.10)
project(lh_pixel LANGUAGES C)
include("../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/size lh_size)
lh_require(pixel/format lh_pixel_format)

lh_part(lh_pixel src/lh/pixel/pixel.c)
target_link_libraries(lh_pixel PUBLIC lh_size)
target_link_libraries(lh_pixel PUBLIC lh_pixel_format)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/pixel)
endif()
