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

lh_types_dep = declare_dependency(
    include_directories: [lh_inc_include],
)

lh_binary_lib = static_library('lh_binary',
    'src/lh/binary/binary.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_binary_dep = declare_dependency(
    link_with: lh_binary_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_checksum_crc32_lib = static_library('lh_checksum_crc32',
    'src/lh/checksum/crc32/crc32.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_checksum_crc32_dep = declare_dependency(
    link_with: lh_checksum_crc32_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_memory_bytes_lib = static_library('lh_memory_bytes',
    'src/lh/memory/bytes/bytes.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_memory_bytes_dep = declare_dependency(
    link_with: lh_memory_bytes_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_math_lib = static_library('lh_math',
    'src/lh/math/math.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_math_dep = declare_dependency(
    link_with: lh_math_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_memory_view_lib = static_library('lh_memory_view',
    'src/lh/memory/view/view.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_math_dep,
        lh_types_dep,
    ],
)
lh_memory_view_dep = declare_dependency(
    link_with: lh_memory_view_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_math_dep,
        lh_types_dep,
    ],
)

lh_text_utf8_lib = static_library('lh_text_utf8',
    'src/lh/text/utf8/utf8.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_text_utf8_dep = declare_dependency(
    link_with: lh_text_utf8_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_text_utf16_lib = static_library('lh_text_utf16',
    'src/lh/text/utf16/utf16.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
        lh_text_utf8_dep,
    ],
)
lh_text_utf16_dep = declare_dependency(
    link_with: lh_text_utf16_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
        lh_text_utf8_dep,
    ],
)

lh_text_lib = static_library('lh_text',
    'src/lh/text/text.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_text_dep = declare_dependency(
    link_with: lh_text_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_pixel_lib = static_library('lh_pixel',
    'src/lh/pixel/pixel.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)
lh_pixel_dep = declare_dependency(
    link_with: lh_pixel_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_types_dep,
    ],
)

lh_elf32_lib = static_library('lh_elf32',
    'src/lh/elf32/elf32.c',
    c_args: lh_part_args,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_binary_dep,
        lh_math_dep,
        lh_memory_view_dep,
        lh_types_dep,
    ],
)
lh_elf32_dep = declare_dependency(
    link_with: lh_elf32_lib,
    include_directories: [lh_inc_include],
    dependencies: [
        lh_binary_dep,
        lh_math_dep,
        lh_memory_view_dep,
        lh_types_dep,
    ],
)

# Hosted ELF fixture, used only by tests in this library or its consumers.
lh_elf32_fixture_lib = static_library('lh_elf32_fixture',
    'tests/src/lh/elf32/fixture.c',
    include_directories: lh_inc_include,
    dependencies: lh_types_dep,
    build_by_default: false,
)
lh_elf32_fixture_dep = declare_dependency(
    link_with: lh_elf32_fixture_lib,
    include_directories: include_directories('tests/src/lh/elf32'),
    dependencies: lh_types_dep,
)

if get_option('lh_tests')
    lh_types_freestanding_probe_lib = static_library('lh_types_freestanding_probe',
        'tests/src/lh/types/freestanding.c',
        'tests/src/lh/numeric/fixed/limits.c',
        'tests/src/lh/size/limits.c',
        'tests/src/lh/address/limits.c',
        c_args: lh_part_args + meson.get_compiler('c').get_supported_arguments(['-nostdinc', '/X']),
        include_directories: [lh_inc_include],
        dependencies: [
            lh_types_dep,
        ],
    )
    lh_types_freestanding_probe_dep = declare_dependency(
        link_with: lh_types_freestanding_probe_lib,
        include_directories: [lh_inc_include],
        dependencies: [
            lh_types_dep,
        ],
    )

    lh_types_tests_exe = executable('lh_types_tests',
        'tests/src/lh/types/test.c',
        dependencies: [
            lh_types_dep,
        ],
    )

    lh_binary_tests_exe = executable('lh_binary_tests',
        'tests/src/lh/binary/test.c',
        dependencies: [
            lh_binary_dep,
        ],
    )

    lh_checksum_crc32_tests_exe = executable('lh_checksum_crc32_tests',
        'tests/src/lh/checksum/test.c',
        dependencies: [
            lh_checksum_crc32_dep,
        ],
    )

    lh_memory_bytes_tests_exe = executable('lh_memory_bytes_tests',
        'tests/src/lh/memory/test.c',
        dependencies: [
            lh_memory_bytes_dep,
        ],
    )

    lh_memory_view_tests_exe = executable('lh_memory_view_tests',
        'tests/src/lh/memory/view/test.c',
        dependencies: [
            lh_memory_view_dep,
        ],
    )

    lh_text_utf8_tests_exe = executable('lh_text_utf8_tests',
        'tests/src/lh/text/utf8/test.c',
        dependencies: [
            lh_text_utf8_dep,
        ],
    )

    lh_text_utf16_tests_exe = executable('lh_text_utf16_tests',
        'tests/src/lh/text/utf16/test.c',
        dependencies: [
            lh_text_utf16_dep,
        ],
    )

    lh_math_tests_exe = executable('lh_math_tests',
        'tests/src/lh/math/test.c',
        dependencies: [
            lh_math_dep,
        ],
    )

    lh_text_tests_exe = executable('lh_text_tests',
        'tests/src/lh/text/test.c',
        dependencies: [
            lh_text_dep,
        ],
    )

    lh_elf32_tests_exe = executable('lh_elf32_tests',
        'tests/src/lh/elf32/test.c',
        dependencies: [
            lh_elf32_dep, lh_elf32_fixture_dep,
        ],
    )

    # The octet type and its signedness must come from the ABI adapter, never from
    # a fallback that would silently change the calling contract.
    lh_types_bad_octet = meson.get_compiler('c').compiles('''
    #ifndef LH_ABI_UINT8_TYPE
    #define LH_ABI_UINT8_TYPE unsigned short
    #endif
    #include "lh/numeric/fixed/types.h"
    int main(void) { return 0; }
    ''', include_directories: lh_inc_include)
    lh_types_bad_sign = meson.get_compiler('c').compiles('''
    #ifndef LH_ABI_UINT32_TYPE
    #define LH_ABI_UINT32_TYPE signed int
    #endif
    #include "lh/numeric/fixed/types.h"
    int main(void) { return 0; }
    ''', include_directories: lh_inc_include)
    lh_fixed_bad_limit = meson.get_compiler('c').compiles('''
    #ifndef LH_INT8_BITS
    #define LH_INT8_BITS 16u
    #endif
    #include "lh/numeric/fixed/limits.h"
    int main(void) { return 0; }
    ''', include_directories: lh_inc_include)
    lh_size_bad_abi = meson.get_compiler('c').compiles('''
    #ifndef LH_ABI_SIZE_TYPE
    #define LH_ABI_SIZE_TYPE signed int
    #endif
    #include "lh/size/types.h"
    int main(void) { return 0; }
    ''', include_directories: lh_inc_include)
    lh_address_bad_abi = meson.get_compiler('c').compiles('''
    #ifndef LH_ABI_UINTPTR_TYPE
    #define LH_ABI_UINTPTR_TYPE signed int
    #endif
    #include "lh/address/types.h"
    int main(void) { return 0; }
    ''', include_directories: lh_inc_include)
    if lh_types_bad_octet or lh_types_bad_sign or lh_fixed_bad_limit or lh_size_bad_abi or lh_address_bad_abi
        error('LH accepted an incompatible primitive ABI or limit')
    endif

    test('types.numeric', lh_types_tests_exe, args: ['numeric'])
    test('types.size', lh_types_tests_exe, args: ['size'])
    test('types.address', lh_types_tests_exe, args: ['address'])
    test('types.boolean', lh_types_tests_exe, args: ['boolean'])
    test('types.null', lh_types_tests_exe, args: ['null'])
    test('binary.read_le', lh_binary_tests_exe, args: ['read_le'])
    test('binary.read_be', lh_binary_tests_exe, args: ['read_be'])
    test('binary.write_le', lh_binary_tests_exe, args: ['write_le'])
    test('binary.write_be', lh_binary_tests_exe, args: ['write_be'])
    test('binary.limits', lh_binary_tests_exe, args: ['limits'])
    test('checksum_crc32.vector', lh_checksum_crc32_tests_exe, args: ['vector'])
    test('checksum_crc32.empty', lh_checksum_crc32_tests_exe, args: ['empty'])
    test('checksum_crc32.incremental', lh_checksum_crc32_tests_exe, args: ['incremental'])
    test('checksum_crc32.detects', lh_checksum_crc32_tests_exe, args: ['detects'])
    test('checksum_crc32.null', lh_checksum_crc32_tests_exe, args: ['null'])
    test('memory_bytes.copy', lh_memory_bytes_tests_exe, args: ['copy'])
    test('memory_bytes.fill', lh_memory_bytes_tests_exe, args: ['fill'])
    test('memory_bytes.zero', lh_memory_bytes_tests_exe, args: ['zero'])
    test('memory_bytes.equal', lh_memory_bytes_tests_exe, args: ['equal'])
    test('memory_bytes.equal_edges', lh_memory_bytes_tests_exe, args: ['equal_edges'])
    test('memory_bytes.empty', lh_memory_bytes_tests_exe, args: ['empty'])
    test('memory_view.read', lh_memory_view_tests_exe, args: ['read'])
    test('memory_view.write', lh_memory_view_tests_exe, args: ['write'])
    test('memory_view.empty', lh_memory_view_tests_exe, args: ['empty'])
    test('text_utf8.vectors', lh_text_utf8_tests_exe, args: ['vectors'])
    test('text_utf8.malformed', lh_text_utf8_tests_exe, args: ['malformed'])
    test('text_utf8.bounds', lh_text_utf8_tests_exe, args: ['bounds'])
    test('text_utf8.roundtrip', lh_text_utf8_tests_exe, args: ['roundtrip'])
    test('text_utf16.vectors', lh_text_utf16_tests_exe, args: ['vectors'])
    test('text_utf16.malformed', lh_text_utf16_tests_exe, args: ['malformed'])
    test('text_utf16.bounds', lh_text_utf16_tests_exe, args: ['bounds'])
    test('text_utf16.roundtrip', lh_text_utf16_tests_exe, args: ['roundtrip'])
    test('text_utf16.transcode', lh_text_utf16_tests_exe, args: ['transcode'])
    test('math.range_size', lh_math_tests_exe, args: ['range_size'])
    test('math.range_u64', lh_math_tests_exe, args: ['range_u64'])
    test('math.add', lh_math_tests_exe, args: ['add'])
    test('math.multiply', lh_math_tests_exe, args: ['multiply'])
    test('math.multiply_u64', lh_math_tests_exe, args: ['multiply_u64'])
    test('math.align', lh_math_tests_exe, args: ['align'])
    test('math.align_u64', lh_math_tests_exe, args: ['align_u64'])
    test('math.shift', lh_math_tests_exe, args: ['shift'])
    test('text.terminated', lh_text_tests_exe, args: ['terminated'])
    test('text.equal', lh_text_tests_exe, args: ['equal'])
    test('elf32.valid', lh_elf32_tests_exe, args: ['valid'])
    test('elf32.truncated', lh_elf32_tests_exe, args: ['truncated'])
    test('elf32.machine', lh_elf32_tests_exe, args: ['machine'])
    test('elf32.magic', lh_elf32_tests_exe, args: ['magic'])
    test('elf32.encoding', lh_elf32_tests_exe, args: ['encoding'])
    test('elf32.class', lh_elf32_tests_exe, args: ['class'])
    test('elf32.table', lh_elf32_tests_exe, args: ['table'])
    test('elf32.count', lh_elf32_tests_exe, args: ['count'])
    test('elf32.sizes', lh_elf32_tests_exe, args: ['sizes'])
    test('elf32.overflow', lh_elf32_tests_exe, args: ['overflow'])
    test('elf32.writable_exec', lh_elf32_tests_exe, args: ['writable_exec'])
    test('elf32.alignment', lh_elf32_tests_exe, args: ['alignment'])
    test('elf32.congruence', lh_elf32_tests_exe, args: ['congruence'])
    test('elf32.entry', lh_elf32_tests_exe, args: ['entry'])
    test('elf32.overlap', lh_elf32_tests_exe, args: ['overlap'])
    test('elf32.unsupported', lh_elf32_tests_exe, args: ['unsupported'])
endif
