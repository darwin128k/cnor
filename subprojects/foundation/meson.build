# Alternative Meson build of the CNOR foundation project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_foundation_dep = declare_dependency(
    include_directories: [cnor_inc_include],
)

cnor_types_dep = declare_dependency(
    include_directories: [cnor_inc_include],
)

cnor_binary_lib = static_library('cnor_binary',
    'src/cnor/binary/binary.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_binary_dep = declare_dependency(
    link_with: cnor_binary_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_checksum_crc32_lib = static_library('cnor_checksum_crc32',
    'src/cnor/checksum/crc32/crc32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_checksum_crc32_dep = declare_dependency(
    link_with: cnor_checksum_crc32_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_memory_bytes_lib = static_library('cnor_memory_bytes',
    'src/cnor/memory/bytes/bytes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_memory_bytes_dep = declare_dependency(
    link_with: cnor_memory_bytes_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_math_lib = static_library('cnor_math',
    'src/cnor/math/math.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_math_dep = declare_dependency(
    link_with: cnor_math_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_memory_view_lib = static_library('cnor_memory_view',
    'src/cnor/memory/view/view.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_math_dep,
        cnor_types_dep,
    ],
)
cnor_memory_view_dep = declare_dependency(
    link_with: cnor_memory_view_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_math_dep,
        cnor_types_dep,
    ],
)

cnor_text_utf8_lib = static_library('cnor_text_utf8',
    'src/cnor/text/utf8/utf8.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_text_utf8_dep = declare_dependency(
    link_with: cnor_text_utf8_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_text_utf16_lib = static_library('cnor_text_utf16',
    'src/cnor/text/utf16/utf16.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_text_utf8_dep,
    ],
)
cnor_text_utf16_dep = declare_dependency(
    link_with: cnor_text_utf16_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
        cnor_text_utf8_dep,
    ],
)

cnor_text_lib = static_library('cnor_text',
    'src/cnor/text/text.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_text_dep = declare_dependency(
    link_with: cnor_text_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_pixel_lib = static_library('cnor_pixel',
    'src/cnor/pixel/pixel.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_pixel_dep = declare_dependency(
    link_with: cnor_pixel_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_elf32_lib = static_library('cnor_elf32',
    'src/cnor/elf32/elf32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_binary_dep,
        cnor_math_dep,
        cnor_memory_view_dep,
        cnor_types_dep,
    ],
)
cnor_elf32_dep = declare_dependency(
    link_with: cnor_elf32_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_binary_dep,
        cnor_math_dep,
        cnor_memory_view_dep,
        cnor_types_dep,
    ],
)

cnor_types_freestanding_probe_lib = static_library('cnor_types_freestanding_probe',
    'tests/src/cnor/types/freestanding.c',
    c_args: cnor_part_args + ['-nostdinc'],
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)
cnor_types_freestanding_probe_dep = declare_dependency(
    link_with: cnor_types_freestanding_probe_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_types_tests_exe = executable('cnor_types_tests',
    'tests/src/cnor/types/test.c',
    dependencies: [
        cnor_types_dep,
    ],
)

cnor_binary_tests_exe = executable('cnor_binary_tests',
    'tests/src/cnor/binary/test.c',
    dependencies: [
        cnor_binary_dep,
    ],
)

cnor_checksum_crc32_tests_exe = executable('cnor_checksum_crc32_tests',
    'tests/src/cnor/checksum/test.c',
    dependencies: [
        cnor_checksum_crc32_dep,
    ],
)

cnor_memory_bytes_tests_exe = executable('cnor_memory_bytes_tests',
    'tests/src/cnor/memory/test.c',
    dependencies: [
        cnor_memory_bytes_dep,
    ],
)

cnor_memory_view_tests_exe = executable('cnor_memory_view_tests',
    'tests/src/cnor/memory/view/test.c',
    dependencies: [
        cnor_memory_view_dep,
    ],
)

cnor_text_utf8_tests_exe = executable('cnor_text_utf8_tests',
    'tests/src/cnor/text/utf8/test.c',
    dependencies: [
        cnor_text_utf8_dep,
    ],
)

cnor_text_utf16_tests_exe = executable('cnor_text_utf16_tests',
    'tests/src/cnor/text/utf16/test.c',
    dependencies: [
        cnor_text_utf16_dep,
    ],
)

cnor_math_tests_exe = executable('cnor_math_tests',
    'tests/src/cnor/math/test.c',
    dependencies: [
        cnor_math_dep,
    ],
)

cnor_text_tests_exe = executable('cnor_text_tests',
    'tests/src/cnor/text/test.c',
    dependencies: [
        cnor_text_dep,
    ],
)

cnor_elf32_tests_exe = executable('cnor_elf32_tests',
    'tests/src/cnor/elf32/test.c',
    'tests/src/cnor/elf32/fixture.c',
    dependencies: [
        cnor_elf32_dep,
    ],
)

# The octet type and its signedness must come from the ABI adapter, never from
# a fallback that would silently change the calling contract.
cnor_types_bad_octet = meson.get_compiler('c').compiles('''
#ifndef CNOR_ABI_UINT8_TYPE
#define CNOR_ABI_UINT8_TYPE unsigned short
#endif
#include "cnor/types/numeric.h"
int main(void) { return 0; }
''', include_directories: cnor_inc_include)
cnor_types_bad_sign = meson.get_compiler('c').compiles('''
#ifndef CNOR_ABI_UINT32_TYPE
#define CNOR_ABI_UINT32_TYPE signed int
#endif
#include "cnor/types/numeric.h"
int main(void) { return 0; }
''', include_directories: cnor_inc_include)
if cnor_types_bad_octet or cnor_types_bad_sign
    error('CNOR accepted an incompatible octet type')
endif

test('types.numeric', cnor_types_tests_exe, args: ['numeric'])
test('types.size', cnor_types_tests_exe, args: ['size'])
test('types.address', cnor_types_tests_exe, args: ['address'])
test('types.boolean', cnor_types_tests_exe, args: ['boolean'])
test('types.null', cnor_types_tests_exe, args: ['null'])
test('binary.read_le', cnor_binary_tests_exe, args: ['read_le'])
test('binary.read_be', cnor_binary_tests_exe, args: ['read_be'])
test('binary.write_le', cnor_binary_tests_exe, args: ['write_le'])
test('binary.write_be', cnor_binary_tests_exe, args: ['write_be'])
test('binary.limits', cnor_binary_tests_exe, args: ['limits'])
test('checksum_crc32.vector', cnor_checksum_crc32_tests_exe, args: ['vector'])
test('checksum_crc32.empty', cnor_checksum_crc32_tests_exe, args: ['empty'])
test('checksum_crc32.incremental', cnor_checksum_crc32_tests_exe, args: ['incremental'])
test('checksum_crc32.detects', cnor_checksum_crc32_tests_exe, args: ['detects'])
test('checksum_crc32.null', cnor_checksum_crc32_tests_exe, args: ['null'])
test('memory_bytes.copy', cnor_memory_bytes_tests_exe, args: ['copy'])
test('memory_bytes.fill', cnor_memory_bytes_tests_exe, args: ['fill'])
test('memory_bytes.zero', cnor_memory_bytes_tests_exe, args: ['zero'])
test('memory_bytes.equal', cnor_memory_bytes_tests_exe, args: ['equal'])
test('memory_bytes.equal_edges', cnor_memory_bytes_tests_exe, args: ['equal_edges'])
test('memory_bytes.empty', cnor_memory_bytes_tests_exe, args: ['empty'])
test('memory_view.read', cnor_memory_view_tests_exe, args: ['read'])
test('memory_view.write', cnor_memory_view_tests_exe, args: ['write'])
test('memory_view.empty', cnor_memory_view_tests_exe, args: ['empty'])
test('text_utf8.vectors', cnor_text_utf8_tests_exe, args: ['vectors'])
test('text_utf8.malformed', cnor_text_utf8_tests_exe, args: ['malformed'])
test('text_utf8.bounds', cnor_text_utf8_tests_exe, args: ['bounds'])
test('text_utf8.roundtrip', cnor_text_utf8_tests_exe, args: ['roundtrip'])
test('text_utf16.vectors', cnor_text_utf16_tests_exe, args: ['vectors'])
test('text_utf16.malformed', cnor_text_utf16_tests_exe, args: ['malformed'])
test('text_utf16.bounds', cnor_text_utf16_tests_exe, args: ['bounds'])
test('text_utf16.roundtrip', cnor_text_utf16_tests_exe, args: ['roundtrip'])
test('text_utf16.transcode', cnor_text_utf16_tests_exe, args: ['transcode'])
test('math.range_size', cnor_math_tests_exe, args: ['range_size'])
test('math.range_u64', cnor_math_tests_exe, args: ['range_u64'])
test('math.add', cnor_math_tests_exe, args: ['add'])
test('math.multiply', cnor_math_tests_exe, args: ['multiply'])
test('math.multiply_u64', cnor_math_tests_exe, args: ['multiply_u64'])
test('math.align', cnor_math_tests_exe, args: ['align'])
test('math.align_u64', cnor_math_tests_exe, args: ['align_u64'])
test('math.shift', cnor_math_tests_exe, args: ['shift'])
test('text.terminated', cnor_text_tests_exe, args: ['terminated'])
test('text.equal', cnor_text_tests_exe, args: ['equal'])
test('elf32.valid', cnor_elf32_tests_exe, args: ['valid'])
test('elf32.truncated', cnor_elf32_tests_exe, args: ['truncated'])
test('elf32.machine', cnor_elf32_tests_exe, args: ['machine'])
test('elf32.magic', cnor_elf32_tests_exe, args: ['magic'])
test('elf32.encoding', cnor_elf32_tests_exe, args: ['encoding'])
test('elf32.class', cnor_elf32_tests_exe, args: ['class'])
test('elf32.table', cnor_elf32_tests_exe, args: ['table'])
test('elf32.count', cnor_elf32_tests_exe, args: ['count'])
test('elf32.sizes', cnor_elf32_tests_exe, args: ['sizes'])
test('elf32.overflow', cnor_elf32_tests_exe, args: ['overflow'])
test('elf32.writable_exec', cnor_elf32_tests_exe, args: ['writable_exec'])
test('elf32.alignment', cnor_elf32_tests_exe, args: ['alignment'])
test('elf32.congruence', cnor_elf32_tests_exe, args: ['congruence'])
test('elf32.entry', cnor_elf32_tests_exe, args: ['entry'])
test('elf32.overlap', cnor_elf32_tests_exe, args: ['overlap'])
test('elf32.unsupported', cnor_elf32_tests_exe, args: ['unsupported'])
