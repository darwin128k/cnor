lh_text_utf16_include = include_directories('include')

lh_text_utf16_lib = static_library('lh_text_utf16',
    'src/lh/text/utf16/utf16.c',
    c_args: lh_part_args,
    include_directories: [lh_text_utf16_include],
    dependencies: [lh_size_dep, lh_numeric_fixed_dep, lh_text_unicode_dep, lh_text_utf8_dep],
)
lh_text_utf16_dep = declare_dependency(
    link_with: lh_text_utf16_lib,
    include_directories: [lh_text_utf16_include],
    dependencies: [
        lh_size_dep,
        lh_numeric_fixed_dep,
        lh_text_utf8_dep.partial_dependency(links: true, link_args: true),
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/text/utf16')
endif
