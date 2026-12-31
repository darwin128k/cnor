# Independently configurable portable LH library.
project('lh', 'c',
    version: '0.1.0',
    default_options: ['c_std=c99', 'c_ext=off', 'warning_level=1'],
)

lh_part_args = meson.get_compiler('c').get_supported_arguments([
    '-ffreestanding', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
])

# Components publish only their own public headers and declared dependencies.
subdir('components/compiler')
subdir('components/base/type')
subdir('components/base')
subdir('components/console/writer')
subdir('components/pixel/format')
subdir('components/binary')
subdir('components/checksum/crc32')
subdir('components/memory/bytes')
subdir('components/math/bit')
subdir('components/math/pow2')
subdir('components/math/align')
subdir('components/math')
subdir('components/bit/ops')
subdir('components/memory/view')
subdir('components/text/unicode')
subdir('components/text/utf8')
subdir('components/text/utf16')
subdir('components/text')
subdir('components/pixel')
subdir('components/elf32/layout')
subdir('components/elf32')
