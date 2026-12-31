lh_bit_ops_include = include_directories('include')
lh_bit_ops_lib = static_library('lh_bit_ops',
    'src/lh/bit/ops/ops.c',
    c_args: lh_part_args,
    include_directories: lh_bit_ops_include,
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep, lh_math_bit_dep],
)
lh_bit_ops_dep = declare_dependency(
    link_with: lh_bit_ops_lib,
    include_directories: lh_bit_ops_include,
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/bit/ops')
endif
