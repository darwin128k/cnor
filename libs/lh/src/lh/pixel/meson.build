lh_pixel_lib = static_library('lh_pixel',
    'pixel.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_pixel_dep = declare_dependency(
    link_with: lh_pixel_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
