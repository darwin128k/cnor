lh_math_range_include = include_directories('include')
lh_math_range_lib = static_library('lh_math_range',
    'src/lh/math/range/range.c',
    c_args: lh_part_args,
    include_directories: lh_math_range_include,
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
lh_math_range_dep = declare_dependency(
    link_with: lh_math_range_lib,
    include_directories: lh_math_range_include,
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/math/range')
endif
