cmake_minimum_required(VERSION 3.10)
project(lh_checksum_crc32 LANGUAGES C)
include("../../../cmake/parts.cmake")
lh_component_tests()
lh_require(core/size lh_size)
lh_require(core/numeric/fixed lh_numeric_fixed)

lh_part(lh_checksum_crc32 src/lh/checksum/crc32/crc32.c)
target_link_libraries(lh_checksum_crc32 PUBLIC lh_size lh_numeric_fixed)

if(LH_PROJECT_TESTS)
    add_subdirectory(tests/src/lh/checksum/crc32)
endif()
