cmake_minimum_required(VERSION 3.10)
project(lh_draw_pixel LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/size lh_size)
lh_require(draw/pixel/format lh_draw_pixel_format)

lh_part(lh_draw_pixel src/lh/draw/pixel/pixel.c)
target_link_libraries(lh_draw_pixel PUBLIC lh_size)
target_link_libraries(lh_draw_pixel PUBLIC lh_draw_pixel_format)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/draw/pixel)
endif()
