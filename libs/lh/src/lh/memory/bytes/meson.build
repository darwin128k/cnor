lh_memory_bytes_lib = static_library('lh_memory_bytes',
    'bytes.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_memory_bytes_dep = declare_dependency(
    link_with: lh_memory_bytes_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
