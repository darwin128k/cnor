lh_str_utf8_include = include_directories('include')

lh_str_utf8_lib = static_library('lh_str_utf8',
    'src/lh/str/utf8/utf8.c',
    c_args: lh_part_args,
    include_directories: [lh_str_utf8_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep, lh_str_unicode_dep],
)
lh_str_utf8_dep = declare_dependency(
    link_with: lh_str_utf8_lib,
    include_directories: [lh_str_utf8_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/str/utf8')
endif
