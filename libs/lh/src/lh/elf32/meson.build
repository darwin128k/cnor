lh_elf32_lib = static_library('lh_elf32',
    'elf32.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_binary_dep,
        lh_math_dep,
        lh_memory_view_dep,
        lh_types_dep,
    ],
)
lh_elf32_dep = declare_dependency(
    link_with: lh_elf32_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_binary_dep,
        lh_math_dep,
        lh_memory_view_dep,
        lh_types_dep,
    ],
)
