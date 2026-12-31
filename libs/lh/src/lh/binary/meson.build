lh_binary_lib = static_library('lh_binary',
    'binary.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_binary_dep = declare_dependency(
    link_with: lh_binary_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
