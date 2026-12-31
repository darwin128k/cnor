lh_type_include = include_directories('include')
lh_type_dep = declare_dependency(
    include_directories: lh_type_include,
    dependencies: lh_compiler_dep,
)

if get_option('lh_tests')
    subdir('tests/src/lh/type')
endif
