lh_math_lib = static_library('lh_math',
    'math.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_math_dep = declare_dependency(
    link_with: lh_math_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
