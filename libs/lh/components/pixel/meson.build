lh_pixel_include = include_directories('include')

lh_pixel_lib = static_library('lh_pixel',
    'src/lh/pixel/pixel.c',
    c_args: lh_part_args,
    include_directories: [lh_pixel_include],
    dependencies: [lh_size_dep, lh_pixel_format_dep],
)
lh_pixel_dep = declare_dependency(
    link_with: lh_pixel_lib,
    include_directories: [lh_pixel_include],
    dependencies: [lh_size_dep, lh_pixel_format_dep],
)

if get_option('lh_tests')
    subdir('tests/src/lh/pixel')
endif
