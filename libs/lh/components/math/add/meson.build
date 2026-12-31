lh_math_add_include = include_directories('include')
lh_math_add_lib = static_library('lh_math_add',
    'src/lh/math/add/add.c',
    c_args: lh_part_args,
    include_directories: lh_math_add_include,
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)
lh_math_add_dep = declare_dependency(
    link_with: lh_math_add_lib,
    include_directories: lh_math_add_include,
    dependencies: [lh_bool_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/math/add')
endif
