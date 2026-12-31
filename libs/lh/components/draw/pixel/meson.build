lh_draw_pixel_include = include_directories('include')

lh_draw_pixel_lib = static_library('lh_draw_pixel',
    'src/lh/draw/pixel/pixel.c',
    c_args: lh_part_args,
    include_directories: [lh_draw_pixel_include],
    dependencies: [lh_size_dep, lh_draw_pixel_format_dep],
)
lh_draw_pixel_dep = declare_dependency(
    link_with: lh_draw_pixel_lib,
    include_directories: [lh_draw_pixel_include],
    dependencies: [lh_size_dep, lh_draw_pixel_format_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/draw/pixel')
endif
