lh_compiler_include = include_directories('include')
lh_compiler_dep = declare_dependency(include_directories: lh_compiler_include)

if get_option('lh_tests')
    subdir('tests/src/lh/compiler')
endif
