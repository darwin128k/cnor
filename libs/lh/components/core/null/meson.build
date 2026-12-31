lh_null_include = include_directories('include')
lh_null_dep = declare_dependency(
    include_directories: lh_null_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/null')
endif
