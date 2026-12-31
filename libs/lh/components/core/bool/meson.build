lh_bool_include = include_directories('include')
lh_bool_dep = declare_dependency(
    include_directories: lh_bool_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/bool')
endif
