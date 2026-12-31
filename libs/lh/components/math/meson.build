lh_math_include = include_directories('include')

lh_math_lib = static_library('lh_math',
    'src/lh/math/math.c',
    c_args: lh_part_args,
    include_directories: [lh_math_include],
    dependencies: [
        lh_math_pow2_dep,
        lh_base_dep,
    ],
)
lh_math_dep = declare_dependency(
    link_with: lh_math_lib,
    include_directories: [lh_math_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_base_dep,
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/math')
endif
