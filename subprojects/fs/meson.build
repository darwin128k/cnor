# Alternative Meson build of the CNOR fs project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')
cnor_inc_root = include_directories('.')

cnor_block_lib = static_library('cnor_block',
    'src/cnor/block/block.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_math_dep, cnor_types_dep],
)
cnor_block_dep = declare_dependency(
    link_with: cnor_block_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_math_dep, cnor_types_dep],
)

cnor_block_bytes_lib = static_library('cnor_block_bytes',
    'src/cnor/block/bytes/bytes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_block_dep, cnor_math_dep, cnor_memory_bytes_dep, cnor_types_dep],
)
cnor_block_bytes_dep = declare_dependency(
    link_with: cnor_block_bytes_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_block_dep, cnor_math_dep, cnor_memory_bytes_dep, cnor_types_dep],
)

cnor_fs_path_lib = static_library('cnor_fs_path',
    'src/cnor/fs/path.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)
cnor_fs_path_dep = declare_dependency(
    link_with: cnor_fs_path_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_types_dep],
)

cnor_vfs_lib = static_library('cnor_vfs',
    'src/cnor/vfs/vfs.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_path_dep, cnor_text_dep, cnor_types_dep],
)
cnor_vfs_dep = declare_dependency(
    link_with: cnor_vfs_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_path_dep, cnor_text_dep, cnor_types_dep],
)

cnor_ramdisk_lib = static_library('cnor_ramdisk',
    'adapters/storage/ramdisk/ramdisk.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_memory_bytes_dep, cnor_types_dep],
)
cnor_ramdisk_dep = declare_dependency(
    link_with: cnor_ramdisk_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_memory_bytes_dep, cnor_types_dep],
)

cnor_extent_lib = static_library('cnor_extent',
    'adapters/storage/extent/extent.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_bytes_dep, cnor_fs_path_dep, cnor_text_dep, cnor_types_dep],
)
cnor_extent_dep = declare_dependency(
    link_with: cnor_extent_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_bytes_dep, cnor_fs_path_dep, cnor_text_dep, cnor_types_dep],
)

cnor_ext2_lib = static_library('cnor_ext2',
    'adapters/storage/ext2/ext2.c',
    'adapters/storage/ext2/reader.c',
    'adapters/storage/ext2/superblock.c',
    'adapters/storage/ext2/group.c',
    'adapters/storage/ext2/inode.c',
    'adapters/storage/ext2/directory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_bytes_dep,
        cnor_fs_path_dep,
        cnor_binary_dep,
        cnor_math_dep,
        cnor_text_utf8_dep,
        cnor_types_dep,
    ],
)
cnor_ext2_dep = declare_dependency(
    link_with: cnor_ext2_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_bytes_dep,
        cnor_fs_path_dep,
        cnor_binary_dep,
        cnor_math_dep,
        cnor_text_utf8_dep,
        cnor_types_dep,
    ],
)

cnor_fat_lib = static_library('cnor_fat',
    'adapters/storage/fat/fat.c',
    'adapters/storage/fat/layout.c',
    'adapters/storage/fat/chain.c',
    'adapters/storage/fat/directory.c',
    'adapters/storage/fat/name.c',
    'adapters/storage/fat/lfn.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_bytes_dep,
        cnor_fs_path_dep,
        cnor_binary_dep,
        cnor_math_dep,
        cnor_memory_bytes_dep,
        cnor_text_utf8_dep,
        cnor_text_utf16_dep,
        cnor_types_dep,
    ],
)
cnor_fat_dep = declare_dependency(
    link_with: cnor_fat_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_bytes_dep,
        cnor_fs_path_dep,
        cnor_binary_dep,
        cnor_math_dep,
        cnor_memory_bytes_dep,
        cnor_text_utf8_dep,
        cnor_text_utf16_dep,
        cnor_types_dep,
    ],
)

cnor_fat_write_lib = static_library('cnor_fat_write',
    'adapters/storage/fat/write/write.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fat_dep, cnor_math_dep, cnor_types_dep],
)
cnor_fat_write_dep = declare_dependency(
    link_with: cnor_fat_write_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fat_dep, cnor_math_dep, cnor_types_dep],
)

cnor_fat16_lib = static_library('cnor_fat16',
    'adapters/storage/fat16/fat16.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_fat_dep, cnor_types_dep],
)
cnor_fat16_dep = declare_dependency(
    link_with: cnor_fat16_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_fat_dep, cnor_types_dep],
)

cnor_fat32_lib = static_library('cnor_fat32',
    'adapters/storage/fat32/fat32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_fat_dep, cnor_types_dep],
)
cnor_fat32_dep = declare_dependency(
    link_with: cnor_fat32_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_fat_dep, cnor_types_dep],
)

cnor_gpt_lib = static_library('cnor_gpt',
    'adapters/storage/gpt/gpt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_dep,
        cnor_binary_dep,
        cnor_checksum_crc32_dep,
        cnor_math_dep,
        cnor_memory_bytes_dep,
        cnor_types_dep,
    ],
)
cnor_gpt_dep = declare_dependency(
    link_with: cnor_gpt_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [
        cnor_block_dep,
        cnor_binary_dep,
        cnor_checksum_crc32_dep,
        cnor_math_dep,
        cnor_memory_bytes_dep,
        cnor_types_dep,
    ],
)

cnor_mstick_pro_lib = static_library('cnor_mstick_pro',
    'adapters/storage/mstick/pro.c', 'adapters/storage/mstick/attributes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_binary_dep, cnor_types_dep],
)
cnor_mstick_pro_dep = declare_dependency(
    link_with: cnor_mstick_pro_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_binary_dep, cnor_types_dep],
)

cnor_mbr_lib = static_library('cnor_mbr',
    'adapters/storage/mbr/mbr.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_binary_dep, cnor_math_dep, cnor_types_dep],
)
cnor_mbr_dep = declare_dependency(
    link_with: cnor_mbr_lib,
    include_directories: [cnor_inc_include, cnor_inc_root],
    dependencies: [cnor_block_dep, cnor_binary_dep, cnor_math_dep, cnor_types_dep],
)

cnor_block_tests_exe = executable('cnor_block_tests',
    'tests/src/cnor/storage/block.c',
    dependencies: [cnor_block_bytes_dep, cnor_ramdisk_dep],
)

cnor_mbr_tests_exe = executable('cnor_mbr_tests',
    'tests/src/adapters/storage/mbr/test.c',
    dependencies: [cnor_mbr_dep, cnor_ramdisk_dep],
)

cnor_gpt_tests_exe = executable('cnor_gpt_tests',
    'tests/src/adapters/storage/gpt/test.c',
    dependencies: [cnor_gpt_dep, cnor_ramdisk_dep],
)

cnor_ext2_tests_exe = executable('cnor_ext2_tests',
    'tests/src/adapters/storage/ext2/test.c',
    dependencies: [cnor_ext2_dep, cnor_vfs_dep, cnor_ramdisk_dep],
)

cnor_mstick_tests_exe = executable('cnor_mstick_tests',
    'tests/src/adapters/storage/mstick/test.c',
    dependencies: [cnor_mstick_pro_dep],
)

cnor_fat16_tests_exe = executable('cnor_fat16_tests',
    'tests/src/adapters/storage/fat16/test.c',
    dependencies: [cnor_fat16_dep, cnor_vfs_dep, cnor_ramdisk_dep],
)

cnor_fat32_tests_exe = executable('cnor_fat32_tests',
    'tests/src/adapters/storage/fat32/test.c',
    dependencies: [cnor_fat32_dep, cnor_fat16_dep, cnor_vfs_dep, cnor_ramdisk_dep],
)

cnor_fat_write_tests_exe = executable('cnor_fat_write_tests',
    'tests/src/adapters/storage/fat/write/test.c',
    dependencies: [cnor_fat_write_dep, cnor_vfs_dep, cnor_ramdisk_dep],
)

cnor_vfs_tests_exe = executable('cnor_vfs_tests',
    'tests/src/cnor/storage/vfs.c',
    dependencies: [cnor_vfs_dep, cnor_extent_dep, cnor_ramdisk_dep],
)

test('block.geometry', cnor_block_tests_exe, args: ['geometry'])
test('block.blocks', cnor_block_tests_exe, args: ['blocks'])
test('block.invalid', cnor_block_tests_exe, args: ['invalid'])
test('block.partial', cnor_block_tests_exe, args: ['partial'])
test('block.byte_bounds', cnor_block_tests_exe, args: ['byte_bounds'])
test('block.readonly', cnor_block_tests_exe, args: ['readonly'])
test('mbr.valid', cnor_mbr_tests_exe, args: ['valid'])
test('mbr.large', cnor_mbr_tests_exe, args: ['large'])
test('mbr.signature', cnor_mbr_tests_exe, args: ['signature'])
test('mbr.overlap', cnor_mbr_tests_exe, args: ['overlap'])
test('mbr.bounds', cnor_mbr_tests_exe, args: ['bounds'])
test('mbr.empty', cnor_mbr_tests_exe, args: ['empty'])
test('mbr.container', cnor_mbr_tests_exe, args: ['container'])
test('mbr.bootflag', cnor_mbr_tests_exe, args: ['bootflag'])
test('mbr.scratch', cnor_mbr_tests_exe, args: ['scratch'])
test('gpt.valid', cnor_gpt_tests_exe, args: ['valid'])
test('gpt.unused', cnor_gpt_tests_exe, args: ['unused'])
test('gpt.index', cnor_gpt_tests_exe, args: ['index'])
test('gpt.range_capacity', cnor_gpt_tests_exe, args: ['range_capacity'])
test('gpt.protective', cnor_gpt_tests_exe, args: ['protective'])
test('gpt.protective_signature', cnor_gpt_tests_exe, args: ['protective_signature'])
test('gpt.signature', cnor_gpt_tests_exe, args: ['signature'])
test('gpt.revision', cnor_gpt_tests_exe, args: ['revision'])
test('gpt.header_crc', cnor_gpt_tests_exe, args: ['header_crc'])
test('gpt.entries_crc', cnor_gpt_tests_exe, args: ['entries_crc'])
test('gpt.backup_crc', cnor_gpt_tests_exe, args: ['backup_crc'])
test('gpt.backup_missing', cnor_gpt_tests_exe, args: ['backup_missing'])
test('gpt.overlap', cnor_gpt_tests_exe, args: ['overlap'])
test('gpt.bounds', cnor_gpt_tests_exe, args: ['bounds'])
test('gpt.unordered', cnor_gpt_tests_exe, args: ['unordered'])
test('gpt.unused_extent', cnor_gpt_tests_exe, args: ['unused_extent'])
test('gpt.scratch', cnor_gpt_tests_exe, args: ['scratch'])
test('ext2.geometry', cnor_ext2_tests_exe, args: ['geometry'])
test('ext2.rejects', cnor_ext2_tests_exe, args: ['rejects'])
test('ext2.args', cnor_ext2_tests_exe, args: ['args'])
test('ext2.overflow', cnor_ext2_tests_exe, args: ['overflow'])
test('ext2.failure', cnor_ext2_tests_exe, args: ['failure'])
test('ext2.listing', cnor_ext2_tests_exe, args: ['listing'])
test('ext2.read', cnor_ext2_tests_exe, args: ['read'])
test('ext2.indirect', cnor_ext2_tests_exe, args: ['indirect'])
test('ext2.dindirect', cnor_ext2_tests_exe, args: ['dindirect'])
test('ext2.hole', cnor_ext2_tests_exe, args: ['hole'])
test('ext2.flags', cnor_ext2_tests_exe, args: ['flags'])
test('ext2.missing', cnor_ext2_tests_exe, args: ['missing'])
test('ext2.mechanisms', cnor_ext2_tests_exe, args: ['mechanisms'])
test('ext2.slots', cnor_ext2_tests_exe, args: ['slots'])
test('ext2.corrupt', cnor_ext2_tests_exe, args: ['corrupt'])
test('mstick.read', cnor_mstick_tests_exe, args: ['read'])
test('mstick.signature', cnor_mstick_tests_exe, args: ['signature'])
test('mstick.duplicate', cnor_mstick_tests_exe, args: ['duplicate'])
test('mstick.attribute_bounds', cnor_mstick_tests_exe, args: ['attribute_bounds'])
test('mstick.geometry', cnor_mstick_tests_exe, args: ['geometry'])
test('mstick.identity', cnor_mstick_tests_exe, args: ['identity'])
test('mstick.ready_timeout', cnor_mstick_tests_exe, args: ['ready_timeout'])
test('mstick.transfer_failure', cnor_mstick_tests_exe, args: ['transfer_failure'])
test('mstick.reject', cnor_mstick_tests_exe, args: ['reject'])
test('fat16.geometry', cnor_fat16_tests_exe, args: ['geometry'])
test('fat16.fragment', cnor_fat16_tests_exe, args: ['fragment'])
test('fat16.io_failure', cnor_fat16_tests_exe, args: ['io_failure'])
test('fat16.empty', cnor_fat16_tests_exe, args: ['empty'])
test('fat16.slots', cnor_fat16_tests_exe, args: ['slots'])
test('fat16.paths', cnor_fat16_tests_exe, args: ['paths'])
test('fat16.listing', cnor_fat16_tests_exe, args: ['listing'])
test('fat16.short_chain', cnor_fat16_tests_exe, args: ['short_chain'])
test('fat16.long_chain', cnor_fat16_tests_exe, args: ['long_chain'])
test('fat16.cycle', cnor_fat16_tests_exe, args: ['cycle'])
test('fat16.directory_cycle', cnor_fat16_tests_exe, args: ['directory_cycle'])
test('fat16.bad_cluster', cnor_fat16_tests_exe, args: ['bad_cluster'])
test('fat16.outside', cnor_fat16_tests_exe, args: ['outside'])
test('fat16.mirror', cnor_fat16_tests_exe, args: ['mirror'])
test('fat16.duplicate', cnor_fat16_tests_exe, args: ['duplicate'])
test('fat32.geometry', cnor_fat32_tests_exe, args: ['geometry'])
test('fat32.fragment', cnor_fat32_tests_exe, args: ['fragment'])
test('fat32.active', cnor_fat32_tests_exe, args: ['active'])
test('fat32.reserved_bits', cnor_fat32_tests_exe, args: ['reserved_bits'])
test('fat32.mirror', cnor_fat32_tests_exe, args: ['mirror'])
test('fat32.cycle', cnor_fat32_tests_exe, args: ['cycle'])
test('fat32.bad_chain', cnor_fat32_tests_exe, args: ['bad_chain'])
test('fat32.bad_checksum', cnor_fat32_tests_exe, args: ['bad_checksum'])
test('fat32.bad_ordinal', cnor_fat32_tests_exe, args: ['bad_ordinal'])
test('fat32.bad_padding', cnor_fat32_tests_exe, args: ['bad_padding'])
test('fat32.bad_type', cnor_fat32_tests_exe, args: ['bad_type'])
test('fat32.duplicate', cnor_fat32_tests_exe, args: ['duplicate'])
test('fat32.unicode', cnor_fat32_tests_exe, args: ['unicode'])
test('fat32.unicode_boundary', cnor_fat32_tests_exe, args: ['unicode_boundary'])
test('fat32.high_start', cnor_fat32_tests_exe, args: ['high_start'])
test('fat32.lfn_limit', cnor_fat32_tests_exe, args: ['lfn_limit'])
test('fat32.lfn_exact', cnor_fat32_tests_exe, args: ['lfn_exact'])
test('fat32.listing', cnor_fat32_tests_exe, args: ['listing'])
test('fat16.write_policy', cnor_fat_write_tests_exe, args: ['16', 'policy'])
test('fat16.write_bounds', cnor_fat_write_tests_exe, args: ['16', 'bounds'])
test('fat16.write_fragment', cnor_fat_write_tests_exe, args: ['16', 'fragment'])
test('fat16.write_large', cnor_fat_write_tests_exe, args: ['16', 'large'])
test('fat16.write_corruption', cnor_fat_write_tests_exe, args: ['16', 'corruption'])
test('fat16.write_write_failure', cnor_fat_write_tests_exe, args: ['16', 'write_failure'])
test('fat16.write_flush_failure', cnor_fat_write_tests_exe, args: ['16', 'flush_failure'])
test('fat32.write_policy', cnor_fat_write_tests_exe, args: ['32', 'policy'])
test('fat32.write_bounds', cnor_fat_write_tests_exe, args: ['32', 'bounds'])
test('fat32.write_fragment', cnor_fat_write_tests_exe, args: ['32', 'fragment'])
test('fat32.write_large', cnor_fat_write_tests_exe, args: ['32', 'large'])
test('fat32.write_corruption', cnor_fat_write_tests_exe, args: ['32', 'corruption'])
test('fat32.write_write_failure', cnor_fat_write_tests_exe, args: ['32', 'write_failure'])
test('fat32.write_flush_failure', cnor_fat_write_tests_exe, args: ['32', 'flush_failure'])
test('vfs.read_write', cnor_vfs_tests_exe, args: ['read_write'])
test('vfs.mounts', cnor_vfs_tests_exe, args: ['mounts'])
test('vfs.paths', cnor_vfs_tests_exe, args: ['paths'])
test('vfs.permissions', cnor_vfs_tests_exe, args: ['permissions'])
test('vfs.lifetime', cnor_vfs_tests_exe, args: ['lifetime'])
test('vfs.bounds', cnor_vfs_tests_exe, args: ['bounds'])
test('vfs.extents', cnor_vfs_tests_exe, args: ['extents'])
test('vfs.close_retry', cnor_vfs_tests_exe, args: ['close_retry'])
test('vfs.listing', cnor_vfs_tests_exe, args: ['listing'])
test('vfs.arguments', cnor_vfs_tests_exe, args: ['arguments'])
test('vfs.release', cnor_vfs_tests_exe, args: ['release'])
