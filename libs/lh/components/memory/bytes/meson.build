lh_memory_bytes_include = include_directories('include')

lh_memory_bytes_lib = static_library('lh_memory_bytes',
    'src/lh/memory/bytes/bytes.c',
    c_args: lh_part_args,
    include_directories: [lh_memory_bytes_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)
lh_memory_bytes_dep = declare_dependency(
    link_with: lh_memory_bytes_lib,
    include_directories: [lh_memory_bytes_include],
    dependencies: [lh_bool_dep, lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/memory/bytes')
endif
