cmake_minimum_required(VERSION 3.10)
project(lh_bit_endian LANGUAGES C)
include("../../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/numeric/fixed lh_numeric_fixed)

lh_part(lh_bit_endian src/lh/bit/endian/endian.c)
target_link_libraries(lh_bit_endian PUBLIC lh_numeric_fixed)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/bit/endian)
endif()
