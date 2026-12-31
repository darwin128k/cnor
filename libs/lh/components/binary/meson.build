lh_binary_include = include_directories('include')

lh_binary_lib = static_library('lh_binary',
    'src/lh/binary/binary.c',
    c_args: lh_part_args,
    include_directories: [lh_binary_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_binary_dep = declare_dependency(
    link_with: lh_binary_lib,
    include_directories: [lh_binary_include],
    dependencies: [
        lh_types_dep,
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/binary')
endif
