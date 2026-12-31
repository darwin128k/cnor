lh_text_utf8_lib = static_library('lh_text_utf8',
    'utf8.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_text_utf8_dep = declare_dependency(
    link_with: lh_text_utf8_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
