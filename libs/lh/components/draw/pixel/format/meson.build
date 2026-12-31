lh_draw_pixel_format_include = include_directories('include')

lh_draw_pixel_format_dep = declare_dependency(
    include_directories: lh_draw_pixel_format_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/draw/pixel/format')
endif
