lh_text_include = include_directories('include')

lh_text_lib = static_library('lh_text',
    'src/lh/text/text.c',
    c_args: lh_part_args,
    include_directories: [lh_text_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_text_dep = declare_dependency(
    link_with: lh_text_lib,
    include_directories: [lh_text_include],
    dependencies: [
        lh_types_dep,
    ],
)

if get_option('lh_tests')
    subdir('tests/src/lh/text')
endif
