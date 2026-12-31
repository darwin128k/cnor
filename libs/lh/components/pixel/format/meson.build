lh_pixel_format_include = include_directories('include')

lh_pixel_format_dep = declare_dependency(
    include_directories: lh_pixel_format_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/pixel/format')
endif
