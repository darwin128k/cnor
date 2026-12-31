lh_elf32_include = include_directories('include')

lh_elf32_lib = static_library('lh_elf32',
    'src/lh/elf32/elf32.c',
    c_args: lh_part_args,
    include_directories: [lh_elf32_include],
    dependencies: [
        lh_math_pow2_dep,
        lh_math_align_dep,
        lh_binary_dep,
        lh_math_dep,
        lh_memory_view_dep,
        lh_base_dep,
        lh_elf32_layout_dep,
    ],
)
lh_elf32_dep = declare_dependency(
    link_with: lh_elf32_lib,
    include_directories: [lh_elf32_include],
    dependencies: [
        lh_math_pow2_dep.partial_dependency(links: true, link_args: true),
        lh_math_align_dep.partial_dependency(links: true, link_args: true),
        lh_binary_dep.partial_dependency(links: true, link_args: true),
        lh_math_dep.partial_dependency(links: true, link_args: true),
        lh_memory_view_dep.partial_dependency(links: true, link_args: true),
        lh_base_dep,
        lh_elf32_layout_dep,
    ],
)

subdir('tests/src/lh/elf32')
