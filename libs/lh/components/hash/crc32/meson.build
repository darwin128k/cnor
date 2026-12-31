lh_hash_crc32_include = include_directories('include')

lh_hash_crc32_lib = static_library('lh_hash_crc32',
    'src/lh/hash/crc32/crc32.c',
    c_args: lh_part_args,
    include_directories: [lh_hash_crc32_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep],
)
lh_hash_crc32_dep = declare_dependency(
    link_with: lh_hash_crc32_lib,
    include_directories: [lh_hash_crc32_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/hash/crc32')
endif
