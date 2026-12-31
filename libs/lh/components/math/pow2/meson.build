lh_math_pow2_include = include_directories('include')
lh_math_pow2_lib = static_library('lh_math_pow2',
    'src/lh/math/pow2/pow2.c',
    c_args: lh_part_args,
    include_directories: lh_math_pow2_include,
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep, lh_math_bit_dep],
)
lh_math_pow2_dep = declare_dependency(
    link_with: lh_math_pow2_lib,
    include_directories: lh_math_pow2_include,
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/math/pow2')
endif
