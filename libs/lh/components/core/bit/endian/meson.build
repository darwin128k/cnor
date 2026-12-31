lh_bit_endian_include = include_directories('include')

lh_bit_endian_lib = static_library('lh_bit_endian',
    'src/lh/bit/endian/endian.c',
    c_args: lh_part_args,
    include_directories: [lh_bit_endian_include],
    dependencies: [lh_numeric_fixed_dep],
)
lh_bit_endian_dep = declare_dependency(
    link_with: lh_bit_endian_lib,
    include_directories: [lh_bit_endian_include],
    dependencies: [lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/bit/endian')
endif
