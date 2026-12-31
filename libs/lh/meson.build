# Independently configurable portable LH library.
project('lh', 'c',
    version: '0.1.0',
    default_options: ['c_std=c99', 'c_ext=off', 'warning_level=1'],
)

lh_part_args = meson.get_compiler('c').get_supported_arguments([
    '-ffreestanding', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
])

# Components publish only their own public headers and declared dependencies.
subdir('components/core/compiler')
subdir('components/core/type')
subdir('components/core/bool')
subdir('components/core/null')
subdir('components/core/config')
subdir('components/core/size')
subdir('components/core/numeric/fixed')
subdir('components/core/addr')
subdir('components/draw/pixel/format')
subdir('components/core/bit/endian')
subdir('components/hash/crc32')
subdir('components/memory/bytes')
subdir('components/math/bit')
subdir('components/math/pow2')
subdir('components/math/align')
subdir('components/math/range')
subdir('components/math/add')
subdir('components/math/multiply')
subdir('components/core/bit')
subdir('components/memory/view')
subdir('components/text/unicode')
subdir('components/text/utf8')
subdir('components/text/utf16')
subdir('components/text')
subdir('components/draw/pixel')
