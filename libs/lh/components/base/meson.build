lh_base_include = include_directories('include')

lh_base_dep = declare_dependency(
    include_directories: lh_base_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/types')
endif
