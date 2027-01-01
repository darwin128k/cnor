# Alternative Meson build of the CNOR fs project.
# CMake stays the reference build; this file mirrors its targets.

cnor_inc_include = include_directories('include')

cnor_fs_headers_dep = declare_dependency(
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_utf16_lib = static_library('cnor_fs_utf16',
    'src/cnor/fs/utf16/utf16.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_fs_utf16_dep = declare_dependency(
    link_with: cnor_fs_utf16_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_block_lib = static_library('cnor_fs_block',
    'src/cnor/fs/block/block.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_fs_block_dep = declare_dependency(
    link_with: cnor_fs_block_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_block_bytes_lib = static_library('cnor_fs_block_bytes',
    'src/cnor/fs/block/bytes/bytes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_block_dep],
)
cnor_fs_block_bytes_dep = declare_dependency(
    link_with: cnor_fs_block_bytes_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_fs_block_dep,
    ],
)

cnor_fs_path_lib = static_library('cnor_fs_path',
    'src/cnor/fs/path.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_fs_path_dep = declare_dependency(
    link_with: cnor_fs_path_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_metadata_lib = static_library('cnor_fs_metadata',
    'src/cnor/fs/metadata.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_fs_metadata_dep = declare_dependency(
    link_with: cnor_fs_metadata_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_clock_seconds_lib = static_library('cnor_fs_clock_seconds',
    'src/cnor/fs/clock/seconds.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)
cnor_fs_clock_seconds_dep = declare_dependency(
    link_with: cnor_fs_clock_seconds_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep],
)

cnor_fs_vfs_lib = static_library('cnor_fs_vfs',
    'src/cnor/fs/vfs/vfs.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_path_dep, lh_dep],
)
cnor_fs_vfs_dep = declare_dependency(
    link_with: cnor_fs_vfs_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_path_dep, lh_dep],
)

cnor_fs_ramdisk_lib = static_library('cnor_fs_ramdisk',
    'adapters/ramdisk/ramdisk.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_block_dep],
)
cnor_fs_ramdisk_dep = declare_dependency(
    link_with: cnor_fs_ramdisk_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_block_dep],
)

cnor_fs_extent_lib = static_library('cnor_fs_extent',
    'adapters/extent/extent.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_bytes_dep, cnor_fs_path_dep, cnor_fs_metadata_dep, lh_dep],
)
cnor_fs_extent_dep = declare_dependency(
    link_with: cnor_fs_extent_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_bytes_dep, cnor_fs_path_dep, cnor_fs_metadata_dep, lh_dep],
)

cnor_fs_ext2_lib = static_library('cnor_fs_ext2',
    'adapters/ext2/ext2.c',
    'adapters/ext2/reader.c',
    'adapters/ext2/superblock.c',
    'adapters/ext2/group.c',
    'adapters/ext2/inode.c',
    'adapters/ext2/directory.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_block_bytes_dep, cnor_fs_path_dep, cnor_fs_metadata_dep, cnor_fs_clock_seconds_dep],
)
cnor_fs_ext2_dep = declare_dependency(
    link_with: cnor_fs_ext2_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_fs_clock_seconds_dep,
        cnor_fs_block_bytes_dep,
        cnor_fs_path_dep, cnor_fs_metadata_dep,
    ],
)

cnor_fs_fat_lib = static_library('cnor_fs_fat',
    'adapters/fat/fat.c',
    'adapters/fat/layout.c',
    'adapters/fat/chain.c',
    'adapters/fat/directory.c',
    'adapters/fat/name.c',
    'adapters/fat/lfn.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_fs_block_bytes_dep,
        cnor_fs_path_dep, cnor_fs_metadata_dep,
        cnor_fs_utf16_dep,
    ],
)
cnor_fs_fat_dep = declare_dependency(
    link_with: cnor_fs_fat_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_fs_block_bytes_dep,
        cnor_fs_path_dep, cnor_fs_metadata_dep,
        cnor_fs_utf16_dep,
    ],
)

cnor_fs_fat_write_lib = static_library('cnor_fs_fat_write',
    'adapters/fat/write/write.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)
cnor_fs_fat_write_dep = declare_dependency(
    link_with: cnor_fs_fat_write_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        lh_dep,
        cnor_fs_fat_dep,
    ],
)

cnor_fs_sd_card_lib = static_library('cnor_fs_sd_card',
    'adapters/sd/card.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)
cnor_fs_sd_card_dep = declare_dependency(
    link_with: cnor_fs_sd_card_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)

cnor_fs_fat_allocation_lib = static_library('cnor_fs_fat_allocation',
    'adapters/fat/allocation/allocation.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)
cnor_fs_fat_allocation_dep = declare_dependency(
    link_with: cnor_fs_fat_allocation_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)

cnor_fs_fat_stamp_lib = static_library('cnor_fs_fat_stamp',
    'adapters/fat/stamp/stamp.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)
cnor_fs_fat_stamp_dep = declare_dependency(
    link_with: cnor_fs_fat_stamp_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)

cnor_fs_fat_resize_lib = static_library('cnor_fs_fat_resize',
    'adapters/fat/resize/resize.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_stamp_dep],
)
cnor_fs_fat_resize_dep = declare_dependency(
    link_with: cnor_fs_fat_resize_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_stamp_dep],
)

cnor_fs_fat_alias_lib = static_library('cnor_fs_fat_alias',
    'adapters/fat/alias/alias.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)
cnor_fs_fat_alias_dep = declare_dependency(
    link_with: cnor_fs_fat_alias_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep],
)

cnor_fs_fat_lfn_encode_lib = static_library('cnor_fs_fat_lfn_encode',
    'adapters/fat/lfn/encode/encode.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_utf16_dep],
)
cnor_fs_fat_lfn_encode_dep = declare_dependency(
    link_with: cnor_fs_fat_lfn_encode_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_utf16_dep],
)

cnor_fs_fat_entry_lib = static_library('cnor_fs_fat_entry',
    'adapters/fat/entry/entry.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_alias_dep, cnor_fs_fat_lfn_encode_dep],
)
cnor_fs_fat_entry_dep = declare_dependency(
    link_with: cnor_fs_fat_entry_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_alias_dep, cnor_fs_fat_lfn_encode_dep],
)

cnor_fs_fat_create_lib = static_library('cnor_fs_fat_create',
    'adapters/fat/create/create.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_entry_dep, cnor_fs_fat_stamp_dep],
)
cnor_fs_fat_create_dep = declare_dependency(
    link_with: cnor_fs_fat_create_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_entry_dep, cnor_fs_fat_stamp_dep],
)

cnor_fs_fat_remove_lib = static_library('cnor_fs_fat_remove',
    'adapters/fat/remove/remove.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep],
)
cnor_fs_fat_remove_dep = declare_dependency(
    link_with: cnor_fs_fat_remove_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep],
)

cnor_fs_fat_mkdir_lib = static_library('cnor_fs_fat_mkdir',
    'adapters/fat/mkdir/mkdir.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_entry_dep, cnor_fs_fat_stamp_dep],
)
cnor_fs_fat_mkdir_dep = declare_dependency(
    link_with: cnor_fs_fat_mkdir_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_allocation_dep, cnor_fs_fat_entry_dep, cnor_fs_fat_stamp_dep],
)

cnor_fs_fat_rename_lib = static_library('cnor_fs_fat_rename',
    'adapters/fat/rename/rename.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_entry_dep],
)
cnor_fs_fat_rename_dep = declare_dependency(
    link_with: cnor_fs_fat_rename_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_fat_dep, cnor_fs_fat_entry_dep],
)

cnor_fs_fat16_lib = static_library('cnor_fs_fat16',
    'adapters/fat16/fat16.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_fat_dep, lh_dep],
)
cnor_fs_fat16_dep = declare_dependency(
    link_with: cnor_fs_fat16_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_fat_dep, lh_dep],
)

cnor_fs_fat32_lib = static_library('cnor_fs_fat32',
    'adapters/fat32/fat32.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_fat_dep, lh_dep],
)
cnor_fs_fat32_dep = declare_dependency(
    link_with: cnor_fs_fat32_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_fat_dep, lh_dep],
)

cnor_fs_gpt_lib = static_library('cnor_fs_gpt',
    'adapters/gpt/gpt.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)
cnor_fs_gpt_dep = declare_dependency(
    link_with: cnor_fs_gpt_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_fs_block_dep,
        lh_dep,
    ],
)

cnor_fs_mstick_pro_lib = static_library('cnor_fs_mstick_pro',
    'adapters/mstick/pro.c', 'adapters/mstick/attributes.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)
cnor_fs_mstick_pro_dep = declare_dependency(
    link_with: cnor_fs_mstick_pro_lib,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)

cnor_fs_mbr_lib = static_library('cnor_fs_mbr',
    'adapters/mbr/mbr.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [cnor_fs_block_dep, lh_dep],
)
cnor_fs_mbr_dep = declare_dependency(
    link_with: cnor_fs_mbr_lib,
    include_directories: [cnor_inc_include],
    dependencies: [
        cnor_fs_block_dep,
        lh_dep,
    ],
)

cnor_fs_block_tests_exe = executable('cnor_fs_block_tests',
    'tests/src/cnor/fs/block.c',
    dependencies: [cnor_fs_block_bytes_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_mbr_tests_exe = executable('cnor_fs_mbr_tests',
    'tests/src/adapters/mbr/test.c',
    dependencies: [cnor_fs_mbr_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_gpt_tests_exe = executable('cnor_fs_gpt_tests',
    'tests/src/adapters/gpt/test.c',
    dependencies: [cnor_fs_gpt_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_clock_tests_exe = executable('cnor_fs_clock_tests',
    'tests/src/cnor/fs/clock.c',
    dependencies: [cnor_fs_clock_seconds_dep],
)
cnor_fs_ext2_tests_exe = executable('cnor_fs_ext2_tests',
    'tests/src/adapters/ext2/test.c',
    dependencies: [cnor_fs_ext2_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_mstick_tests_exe = executable('cnor_fs_mstick_tests',
    'tests/src/adapters/mstick/test.c',
    dependencies: [cnor_fs_mstick_pro_dep],
)

cnor_fs_sd_tests_exe = executable('cnor_fs_sd_tests',
    'tests/src/adapters/sd/card.c',
    dependencies: [cnor_fs_sd_card_dep],
)

cnor_fs_fat16_tests_exe = executable('cnor_fs_fat16_tests',
    'tests/src/adapters/fat16/test.c',
    dependencies: [cnor_fs_fat16_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_fat32_tests_exe = executable('cnor_fs_fat32_tests',
    'tests/src/adapters/fat32/test.c',
    dependencies: [cnor_fs_fat32_dep, cnor_fs_fat16_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_fat_write_tests_exe = executable('cnor_fs_fat_write_tests',
    'tests/src/adapters/fat/write/test.c',
    dependencies: [cnor_fs_fat_write_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_fat_alias_tests_exe = executable('cnor_fs_fat_alias_tests',
    'tests/src/adapters/fat/alias.c',
    dependencies: [cnor_fs_fat_alias_dep, cnor_fs_fat_lfn_encode_dep],
)

cnor_fs_fat_grow_tests_exe = executable('cnor_fs_fat_grow_tests',
    'tests/src/adapters/fat/grow.c',
    dependencies: [cnor_fs_fat_rename_dep, cnor_fs_fat_remove_dep, cnor_fs_fat_mkdir_dep, cnor_fs_fat_resize_dep, cnor_fs_fat_create_dep, cnor_fs_fat_stamp_dep, cnor_fs_fat_write_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)

cnor_fs_vfs_tests_exe = executable('cnor_fs_vfs_tests',
    'tests/src/cnor/fs/vfs.c',
    dependencies: [cnor_fs_vfs_dep, cnor_fs_extent_dep, cnor_fs_ramdisk_dep],
)

test('fs.block.geometry', cnor_fs_block_tests_exe, args: ['geometry'])
test('fs.block.blocks', cnor_fs_block_tests_exe, args: ['blocks'])
test('fs.block.invalid', cnor_fs_block_tests_exe, args: ['invalid'])
test('fs.block.partial', cnor_fs_block_tests_exe, args: ['partial'])
test('fs.block.byte_bounds', cnor_fs_block_tests_exe, args: ['byte_bounds'])
test('fs.block.readonly', cnor_fs_block_tests_exe, args: ['readonly'])
test('fs.mbr.valid', cnor_fs_mbr_tests_exe, args: ['valid'])
test('fs.mbr.large', cnor_fs_mbr_tests_exe, args: ['large'])
test('fs.mbr.signature', cnor_fs_mbr_tests_exe, args: ['signature'])
test('fs.mbr.overlap', cnor_fs_mbr_tests_exe, args: ['overlap'])
test('fs.mbr.bounds', cnor_fs_mbr_tests_exe, args: ['bounds'])
test('fs.mbr.empty', cnor_fs_mbr_tests_exe, args: ['empty'])
test('fs.mbr.container', cnor_fs_mbr_tests_exe, args: ['container'])
test('fs.mbr.bootflag', cnor_fs_mbr_tests_exe, args: ['bootflag'])
test('fs.mbr.scratch', cnor_fs_mbr_tests_exe, args: ['scratch'])
test('fs.gpt.valid', cnor_fs_gpt_tests_exe, args: ['valid'])
test('fs.gpt.unused', cnor_fs_gpt_tests_exe, args: ['unused'])
test('fs.gpt.index', cnor_fs_gpt_tests_exe, args: ['index'])
test('fs.gpt.range_capacity', cnor_fs_gpt_tests_exe, args: ['range_capacity'])
test('fs.gpt.protective', cnor_fs_gpt_tests_exe, args: ['protective'])
test('fs.gpt.protective_signature', cnor_fs_gpt_tests_exe, args: ['protective_signature'])
test('fs.gpt.signature', cnor_fs_gpt_tests_exe, args: ['signature'])
test('fs.gpt.revision', cnor_fs_gpt_tests_exe, args: ['revision'])
test('fs.gpt.header_crc', cnor_fs_gpt_tests_exe, args: ['header_crc'])
test('fs.gpt.entries_crc', cnor_fs_gpt_tests_exe, args: ['entries_crc'])
test('fs.gpt.backup_crc', cnor_fs_gpt_tests_exe, args: ['backup_crc'])
test('fs.gpt.backup_missing', cnor_fs_gpt_tests_exe, args: ['backup_missing'])
test('fs.gpt.overlap', cnor_fs_gpt_tests_exe, args: ['overlap'])
test('fs.gpt.bounds', cnor_fs_gpt_tests_exe, args: ['bounds'])
test('fs.gpt.unordered', cnor_fs_gpt_tests_exe, args: ['unordered'])
test('fs.gpt.unused_extent', cnor_fs_gpt_tests_exe, args: ['unused_extent'])
test('fs.gpt.scratch', cnor_fs_gpt_tests_exe, args: ['scratch'])
test('fs.clock.days', cnor_fs_clock_tests_exe, args: ['days'])
test('fs.clock.range', cnor_fs_clock_tests_exe, args: ['range'])
test('fs.ext2.geometry', cnor_fs_ext2_tests_exe, args: ['geometry'])
test('fs.ext2.rejects', cnor_fs_ext2_tests_exe, args: ['rejects'])
test('fs.ext2.args', cnor_fs_ext2_tests_exe, args: ['args'])
test('fs.ext2.overflow', cnor_fs_ext2_tests_exe, args: ['overflow'])
test('fs.ext2.failure', cnor_fs_ext2_tests_exe, args: ['failure'])
test('fs.ext2.listing', cnor_fs_ext2_tests_exe, args: ['listing'])
test('fs.ext2.read', cnor_fs_ext2_tests_exe, args: ['read'])
test('fs.ext2.indirect', cnor_fs_ext2_tests_exe, args: ['indirect'])
test('fs.ext2.dindirect', cnor_fs_ext2_tests_exe, args: ['dindirect'])
test('fs.ext2.hole', cnor_fs_ext2_tests_exe, args: ['hole'])
test('fs.ext2.flags', cnor_fs_ext2_tests_exe, args: ['flags'])
test('fs.ext2.missing', cnor_fs_ext2_tests_exe, args: ['missing'])
test('fs.ext2.mechanisms', cnor_fs_ext2_tests_exe, args: ['mechanisms'])
test('fs.ext2.slots', cnor_fs_ext2_tests_exe, args: ['slots'])
test('fs.ext2.corrupt', cnor_fs_ext2_tests_exe, args: ['corrupt'])
test('fs.ext2.dates', cnor_fs_ext2_tests_exe, args: ['dates'])
test('fs.mstick.read', cnor_fs_mstick_tests_exe, args: ['read'])
test('fs.mstick.signature', cnor_fs_mstick_tests_exe, args: ['signature'])
test('fs.mstick.duplicate', cnor_fs_mstick_tests_exe, args: ['duplicate'])
test('fs.mstick.attribute_bounds', cnor_fs_mstick_tests_exe, args: ['attribute_bounds'])
test('fs.mstick.geometry', cnor_fs_mstick_tests_exe, args: ['geometry'])
test('fs.mstick.identity', cnor_fs_mstick_tests_exe, args: ['identity'])
test('fs.mstick.ready_timeout', cnor_fs_mstick_tests_exe, args: ['ready_timeout'])
test('fs.mstick.transfer_failure', cnor_fs_mstick_tests_exe, args: ['transfer_failure'])
test('fs.mstick.reject', cnor_fs_mstick_tests_exe, args: ['reject'])
test('fs.sd.standard', cnor_fs_sd_tests_exe, args: ['standard'])
test('fs.sd.old', cnor_fs_sd_tests_exe, args: ['old'])
test('fs.sd.high', cnor_fs_sd_tests_exe, args: ['high'])
test('fs.sd.absent', cnor_fs_sd_tests_exe, args: ['absent'])
test('fs.sd.failure', cnor_fs_sd_tests_exe, args: ['failure'])
test('fs.fat16.geometry', cnor_fs_fat16_tests_exe, args: ['geometry'])
test('fs.fat16.fragment', cnor_fs_fat16_tests_exe, args: ['fragment'])
test('fs.fat16.io_failure', cnor_fs_fat16_tests_exe, args: ['io_failure'])
test('fs.fat16.empty', cnor_fs_fat16_tests_exe, args: ['empty'])
test('fs.fat16.slots', cnor_fs_fat16_tests_exe, args: ['slots'])
test('fs.fat16.paths', cnor_fs_fat16_tests_exe, args: ['paths'])
test('fs.fat16.listing', cnor_fs_fat16_tests_exe, args: ['listing'])
test('fs.fat16.short_chain', cnor_fs_fat16_tests_exe, args: ['short_chain'])
test('fs.fat16.long_chain', cnor_fs_fat16_tests_exe, args: ['long_chain'])
test('fs.fat16.cycle', cnor_fs_fat16_tests_exe, args: ['cycle'])
test('fs.fat16.directory_cycle', cnor_fs_fat16_tests_exe, args: ['directory_cycle'])
test('fs.fat16.bad_cluster', cnor_fs_fat16_tests_exe, args: ['bad_cluster'])
test('fs.fat16.outside', cnor_fs_fat16_tests_exe, args: ['outside'])
test('fs.fat16.mirror', cnor_fs_fat16_tests_exe, args: ['mirror'])
test('fs.fat16.duplicate', cnor_fs_fat16_tests_exe, args: ['duplicate'])
test('fs.fat32.geometry', cnor_fs_fat32_tests_exe, args: ['geometry'])
test('fs.fat32.fragment', cnor_fs_fat32_tests_exe, args: ['fragment'])
test('fs.fat32.active', cnor_fs_fat32_tests_exe, args: ['active'])
test('fs.fat32.reserved_bits', cnor_fs_fat32_tests_exe, args: ['reserved_bits'])
test('fs.fat32.mirror', cnor_fs_fat32_tests_exe, args: ['mirror'])
test('fs.fat32.cycle', cnor_fs_fat32_tests_exe, args: ['cycle'])
test('fs.fat32.bad_chain', cnor_fs_fat32_tests_exe, args: ['bad_chain'])
test('fs.fat32.bad_checksum', cnor_fs_fat32_tests_exe, args: ['bad_checksum'])
test('fs.fat32.bad_ordinal', cnor_fs_fat32_tests_exe, args: ['bad_ordinal'])
test('fs.fat32.bad_padding', cnor_fs_fat32_tests_exe, args: ['bad_padding'])
test('fs.fat32.bad_type', cnor_fs_fat32_tests_exe, args: ['bad_type'])
test('fs.fat32.duplicate', cnor_fs_fat32_tests_exe, args: ['duplicate'])
test('fs.fat32.unicode', cnor_fs_fat32_tests_exe, args: ['unicode'])
test('fs.fat32.unicode_boundary', cnor_fs_fat32_tests_exe, args: ['unicode_boundary'])
test('fs.fat32.high_start', cnor_fs_fat32_tests_exe, args: ['high_start'])
test('fs.fat32.lfn_limit', cnor_fs_fat32_tests_exe, args: ['lfn_limit'])
test('fs.fat32.lfn_exact', cnor_fs_fat32_tests_exe, args: ['lfn_exact'])
test('fs.fat32.listing', cnor_fs_fat32_tests_exe, args: ['listing'])
test('fs.fat16.write_policy', cnor_fs_fat_write_tests_exe, args: ['16', 'policy'])
test('fs.fat16.write_bounds', cnor_fs_fat_write_tests_exe, args: ['16', 'bounds'])
test('fs.fat16.write_fragment', cnor_fs_fat_write_tests_exe, args: ['16', 'fragment'])
test('fs.fat16.write_large', cnor_fs_fat_write_tests_exe, args: ['16', 'large'])
test('fs.fat16.write_corruption', cnor_fs_fat_write_tests_exe, args: ['16', 'corruption'])
test('fs.fat16.write_write_failure', cnor_fs_fat_write_tests_exe, args: ['16', 'write_failure'])
test('fs.fat16.write_flush_failure', cnor_fs_fat_write_tests_exe, args: ['16', 'flush_failure'])
test('fs.fat32.write_policy', cnor_fs_fat_write_tests_exe, args: ['32', 'policy'])
test('fs.fat32.write_bounds', cnor_fs_fat_write_tests_exe, args: ['32', 'bounds'])
test('fs.fat32.write_fragment', cnor_fs_fat_write_tests_exe, args: ['32', 'fragment'])
test('fs.fat32.write_large', cnor_fs_fat_write_tests_exe, args: ['32', 'large'])
test('fs.fat32.write_corruption', cnor_fs_fat_write_tests_exe, args: ['32', 'corruption'])
test('fs.fat32.write_write_failure', cnor_fs_fat_write_tests_exe, args: ['32', 'write_failure'])
test('fs.fat32.write_flush_failure', cnor_fs_fat_write_tests_exe, args: ['32', 'flush_failure'])
test('fs.fat_alias.alias', cnor_fs_fat_alias_tests_exe, args: ['alias'])
test('fs.fat_alias.encode', cnor_fs_fat_alias_tests_exe, args: ['encode'])
test('fs.fat16.grow_create', cnor_fs_fat_grow_tests_exe, args: ['16', 'create'])
test('fs.fat16.grow_grow', cnor_fs_fat_grow_tests_exe, args: ['16', 'grow'])
test('fs.fat16.grow_shrink', cnor_fs_fat_grow_tests_exe, args: ['16', 'shrink'])
test('fs.fat16.grow_refuse', cnor_fs_fat_grow_tests_exe, args: ['16', 'refuse'])
test('fs.fat16.grow_directory', cnor_fs_fat_grow_tests_exe, args: ['16', 'directory'])
test('fs.fat16.grow_remove', cnor_fs_fat_grow_tests_exe, args: ['16', 'remove'])
test('fs.fat16.grow_mkdir', cnor_fs_fat_grow_tests_exe, args: ['16', 'mkdir'])
test('fs.fat16.grow_rename', cnor_fs_fat_grow_tests_exe, args: ['16', 'rename'])
test('fs.fat16.grow_rename_failure', cnor_fs_fat_grow_tests_exe, args: ['16', 'rename_failure'])
test('fs.fat16.grow_long', cnor_fs_fat_grow_tests_exe, args: ['16', 'long'])
test('fs.fat16.grow_long_failure', cnor_fs_fat_grow_tests_exe, args: ['16', 'long_failure'])
test('fs.fat16.grow_stamp', cnor_fs_fat_grow_tests_exe, args: ['16', 'stamp'])
test('fs.fat16.grow_sequential', cnor_fs_fat_grow_tests_exe, args: ['16', 'sequential'])
test('fs.fat16.grow_space', cnor_fs_fat_grow_tests_exe, args: ['16', 'space'])
test('fs.fat16.grow_failure', cnor_fs_fat_grow_tests_exe, args: ['16', 'failure'])
test('fs.fat16.grow_interruption', cnor_fs_fat_grow_tests_exe, args: ['16', 'interruption'])
test('fs.fat32.grow_create', cnor_fs_fat_grow_tests_exe, args: ['32', 'create'])
test('fs.fat32.grow_grow', cnor_fs_fat_grow_tests_exe, args: ['32', 'grow'])
test('fs.fat32.grow_shrink', cnor_fs_fat_grow_tests_exe, args: ['32', 'shrink'])
test('fs.fat32.grow_refuse', cnor_fs_fat_grow_tests_exe, args: ['32', 'refuse'])
test('fs.fat32.grow_directory', cnor_fs_fat_grow_tests_exe, args: ['32', 'directory'])
test('fs.fat32.grow_remove', cnor_fs_fat_grow_tests_exe, args: ['32', 'remove'])
test('fs.fat32.grow_mkdir', cnor_fs_fat_grow_tests_exe, args: ['32', 'mkdir'])
test('fs.fat32.grow_rename', cnor_fs_fat_grow_tests_exe, args: ['32', 'rename'])
test('fs.fat32.grow_rename_failure', cnor_fs_fat_grow_tests_exe, args: ['32', 'rename_failure'])
test('fs.fat32.grow_long', cnor_fs_fat_grow_tests_exe, args: ['32', 'long'])
test('fs.fat32.grow_long_failure', cnor_fs_fat_grow_tests_exe, args: ['32', 'long_failure'])
test('fs.fat32.grow_stamp', cnor_fs_fat_grow_tests_exe, args: ['32', 'stamp'])
test('fs.fat32.grow_sequential', cnor_fs_fat_grow_tests_exe, args: ['32', 'sequential'])
test('fs.fat32.grow_space', cnor_fs_fat_grow_tests_exe, args: ['32', 'space'])
test('fs.fat32.grow_failure', cnor_fs_fat_grow_tests_exe, args: ['32', 'failure'])
test('fs.fat32.grow_interruption', cnor_fs_fat_grow_tests_exe, args: ['32', 'interruption'])
test('fs.vfs.read_write', cnor_fs_vfs_tests_exe, args: ['read_write'])
test('fs.vfs.mounts', cnor_fs_vfs_tests_exe, args: ['mounts'])
test('fs.vfs.paths', cnor_fs_vfs_tests_exe, args: ['paths'])
test('fs.vfs.permissions', cnor_fs_vfs_tests_exe, args: ['permissions'])
test('fs.vfs.lifetime', cnor_fs_vfs_tests_exe, args: ['lifetime'])
test('fs.vfs.bounds', cnor_fs_vfs_tests_exe, args: ['bounds'])
test('fs.vfs.extents', cnor_fs_vfs_tests_exe, args: ['extents'])
test('fs.vfs.close_retry', cnor_fs_vfs_tests_exe, args: ['close_retry'])
test('fs.vfs.listing', cnor_fs_vfs_tests_exe, args: ['listing'])
test('fs.vfs.arguments', cnor_fs_vfs_tests_exe, args: ['arguments'])
test('fs.vfs.release', cnor_fs_vfs_tests_exe, args: ['release'])

cnor_fs_utf16_tests_exe = executable('cnor_fs_utf16_tests',
    'tests/src/cnor/fs/utf16.c',
    dependencies: [cnor_fs_utf16_dep],
)
test('fs.utf16.vectors', cnor_fs_utf16_tests_exe, args: ['vectors'])
test('fs.utf16.malformed', cnor_fs_utf16_tests_exe, args: ['malformed'])
test('fs.utf16.bounds', cnor_fs_utf16_tests_exe, args: ['bounds'])
test('fs.utf16.roundtrip', cnor_fs_utf16_tests_exe, args: ['roundtrip'])
test('fs.utf16.transcode', cnor_fs_utf16_tests_exe, args: ['transcode'])
