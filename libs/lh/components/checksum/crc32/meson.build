lh_checksum_crc32_include = include_directories('include')

lh_checksum_crc32_lib = static_library('lh_checksum_crc32',
    'src/lh/checksum/crc32/crc32.c',
    c_args: lh_part_args,
    include_directories: [lh_checksum_crc32_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep],
)
lh_checksum_crc32_dep = declare_dependency(
    link_with: lh_checksum_crc32_lib,
    include_directories: [lh_checksum_crc32_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/checksum/crc32')
endif
