lh_str_include = include_directories('include')

lh_str_lib = static_library('lh_str',
    'src/lh/str/str.c',
    c_args: lh_part_args,
    include_directories: [lh_str_include],
    dependencies: [lh_bool_dep, lh_size_dep],
)
lh_str_dep = declare_dependency(
    link_with: lh_str_lib,
    include_directories: [lh_str_include],
    dependencies: [lh_bool_dep, lh_size_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/str')
endif
