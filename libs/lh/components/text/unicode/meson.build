lh_text_unicode_include = include_directories('include')

lh_text_unicode_dep = declare_dependency(
    include_directories: lh_text_unicode_include,
)

if get_option('lh_tests')
    subdir('tests/src/lh/text/unicode')
endif
