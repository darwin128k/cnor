lh_base_type_include = include_directories('include')
lh_base_type_dep = declare_dependency(
    include_directories: lh_base_type_include,
    dependencies: lh_compiler_dep,
)

if get_option('lh_tests')
    subdir('tests/src/lh/base/type')
endif
