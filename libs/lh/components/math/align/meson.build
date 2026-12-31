lh_math_align_include = include_directories('include')
lh_math_align_lib = static_library('lh_math_align',
    'src/lh/math/align/align.c',
    c_args: lh_part_args,
    include_directories: lh_math_align_include,
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep, lh_math_pow2_dep],
)
lh_math_align_dep = declare_dependency(
    link_with: lh_math_align_lib,
    include_directories: lh_math_align_include,
    dependencies: [
        lh_bool_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/math/align')
endif
