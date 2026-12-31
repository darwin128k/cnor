lh_memory_view_include = include_directories('include')

lh_memory_view_lib = static_library('lh_memory_view',
    'src/lh/memory/view/view.c',
    c_args: lh_part_args,
    include_directories: [lh_memory_view_include],
    dependencies: [lh_math_range_dep, lh_null_dep, lh_size_dep, lh_numeric_fixed_dep],
)
lh_memory_view_dep = declare_dependency(
    link_with: lh_memory_view_lib,
    include_directories: [lh_memory_view_include],
    dependencies: [
        lh_math_range_dep.partial_dependency(links: true, link_args: true),
        lh_null_dep,
        lh_size_dep,
        lh_numeric_fixed_dep,
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/memory/view')
endif
