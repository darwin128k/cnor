lh_types_include = include_directories('include')

lh_types_dep = declare_dependency(
    include_directories: lh_types_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/types')
endif
