lh_memory_view_lib = static_library('lh_memory_view',
    'view.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_math_dep,
        lh_types_dep,
    ],
)
lh_memory_view_dep = declare_dependency(
    link_with: lh_memory_view_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_math_dep,
        lh_types_dep,
    ],
)
