# Independently configurable portable LH library.
project('lh', 'c',
    version: '0.1.0',
    default_options: ['c_std=c99', 'c_ext=off', 'warning_level=1'],
)

lh_part_args = meson.get_compiler('c').get_supported_arguments([
    '-ffreestanding', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
])

lh_inc_include = include_directories('include')

lh_headers_dep = declare_dependency(
    include_directories: [lh_inc_include],
)

# Module directories own their libraries and direct dependencies.
subdir('src/lh/types')
subdir('src/lh/binary')
subdir('src/lh/checksum/crc32')
subdir('src/lh/memory/bytes')
subdir('src/lh/math')
subdir('src/lh/memory/view')
subdir('src/lh/text/utf8')
subdir('src/lh/text/utf16')
subdir('src/lh/text')
subdir('src/lh/pixel')
subdir('src/lh/elf32')

# The fixture is available to consumers even if hosted tests are disabled.
subdir('tests/src/lh/elf32')

if get_option('lh_tests')
    subdir('tests/src/lh/types')
    subdir('tests/src/lh/binary')
    subdir('tests/src/lh/checksum')
    subdir('tests/src/lh/memory')
    subdir('tests/src/lh/memory/view')
    subdir('tests/src/lh/text/utf8')
    subdir('tests/src/lh/text/utf16')
    subdir('tests/src/lh/math')
    subdir('tests/src/lh/text')
endif
