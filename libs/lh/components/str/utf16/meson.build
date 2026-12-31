lh_str_utf16_include = include_directories('include')

lh_str_utf16_lib = static_library('lh_str_utf16',
    'src/lh/str/utf16/utf16.c',
    c_args: lh_part_args,
    include_directories: [lh_str_utf16_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep, lh_str_unicode_dep, lh_str_utf8_dep],
)
lh_str_utf16_dep = declare_dependency(
    link_with: lh_str_utf16_lib,
    include_directories: [lh_str_utf16_include],
    dependencies: [
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_str_utf8_dep.partial_dependency(links: true, link_args: true),
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/str/utf16')
endif
