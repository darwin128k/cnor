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

cnor_fs_vfs_read_lib = static_library('cnor_fs_vfs_read',
    'src/cnor/fs/vfs/read/read.c',
    c_args: cnor_part_args,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_dep],
)
cnor_fs_vfs_read_dep = declare_dependency(
    link_with: cnor_fs_vfs_read_lib,
    include_directories: [cnor_inc_include],
    dependencies: [lh_dep, cnor_fs_vfs_dep],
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
    dependencies: [cnor_test_dep, cnor_fs_block_bytes_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_block_tests', cnor_fs_block_tests_exe)

cnor_fs_mbr_tests_exe = executable('cnor_fs_mbr_tests',
    'tests/src/adapters/mbr/test.c',
    dependencies: [cnor_test_dep, cnor_fs_mbr_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_mbr_tests', cnor_fs_mbr_tests_exe)

cnor_fs_gpt_tests_exe = executable('cnor_fs_gpt_tests',
    'tests/src/adapters/gpt/test.c',
    dependencies: [cnor_test_dep, cnor_fs_gpt_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_gpt_tests', cnor_fs_gpt_tests_exe)

cnor_fs_clock_tests_exe = executable('cnor_fs_clock_tests',
    'tests/src/cnor/fs/clock.c',
    dependencies: [cnor_test_dep, cnor_fs_clock_seconds_dep],
)
test('cnor_fs_clock_tests', cnor_fs_clock_tests_exe)
cnor_fs_ext2_tests_exe = executable('cnor_fs_ext2_tests',
    'tests/src/adapters/ext2/test.c',
    dependencies: [cnor_test_dep, cnor_fs_ext2_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_ext2_tests', cnor_fs_ext2_tests_exe)

cnor_fs_ext2_image_tests_exe = executable('cnor_fs_ext2_image_tests',
    'tests/src/adapters/ext2/image.c',
    dependencies: [cnor_test_dep, cnor_fs_ext2_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_ext2_image_tests', cnor_fs_ext2_image_tests_exe)

cnor_fs_mstick_tests_exe = executable('cnor_fs_mstick_tests',
    'tests/src/adapters/mstick/test.c',
    dependencies: [cnor_test_dep, cnor_fs_mstick_pro_dep],
)
test('cnor_fs_mstick_tests', cnor_fs_mstick_tests_exe)

cnor_fs_sd_tests_exe = executable('cnor_fs_sd_tests',
    'tests/src/adapters/sd/card.c',
    dependencies: [cnor_test_dep, cnor_fs_sd_card_dep],
)
test('cnor_fs_sd_tests', cnor_fs_sd_tests_exe)

cnor_fs_fat16_tests_exe = executable('cnor_fs_fat16_tests',
    'tests/src/adapters/fat16/test.c',
    dependencies: [cnor_test_dep, cnor_fs_fat16_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_fat16_tests', cnor_fs_fat16_tests_exe)

cnor_fs_fat32_tests_exe = executable('cnor_fs_fat32_tests',
    'tests/src/adapters/fat32/test.c',
    dependencies: [cnor_test_dep, cnor_fs_fat32_dep, cnor_fs_fat16_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_fat32_tests', cnor_fs_fat32_tests_exe)

cnor_fs_fat_alias_tests_exe = executable('cnor_fs_fat_alias_tests',
    'tests/src/adapters/fat/alias.c',
    dependencies: [cnor_test_dep, cnor_fs_fat_alias_dep, cnor_fs_fat_lfn_encode_dep],
)
test('cnor_fs_fat_alias_tests', cnor_fs_fat_alias_tests_exe)

foreach variant : ['fat16', 'fat32']
    wide = variant == 'fat32' ? '1' : '0'
    write_name = 'cnor_fs_' + variant + '_write_tests'
    grow_name = 'cnor_fs_' + variant + '_grow_tests'
    write_exe = executable(write_name,
        'tests/src/adapters/fat/write/test.c',
        c_args: ['-DCNOR_TEST_FAT_WIDE=' + wide],
        dependencies: [cnor_test_dep, cnor_fs_fat_write_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
    )
    test(write_name, write_exe)
    grow_exe = executable(grow_name,
        'tests/src/adapters/fat/grow.c',
        c_args: ['-DCNOR_TEST_FAT_WIDE=' + wide],
        dependencies: [cnor_test_dep, cnor_fs_fat_rename_dep, cnor_fs_fat_remove_dep, cnor_fs_fat_mkdir_dep, cnor_fs_fat_resize_dep, cnor_fs_fat_create_dep, cnor_fs_fat_stamp_dep, cnor_fs_fat_write_dep, cnor_fs_vfs_dep, cnor_fs_ramdisk_dep],
    )
    test(grow_name, grow_exe)
endforeach

cnor_fs_vfs_tests_exe = executable('cnor_fs_vfs_tests',
    'tests/src/cnor/fs/vfs.c',
    dependencies: [cnor_test_dep, cnor_fs_vfs_read_dep, cnor_fs_extent_dep, cnor_fs_ramdisk_dep],
)
test('cnor_fs_vfs_tests', cnor_fs_vfs_tests_exe)

cnor_fs_utf16_tests_exe = executable('cnor_fs_utf16_tests',
    'tests/src/cnor/fs/utf16.c',
    dependencies: [cnor_test_dep, cnor_fs_utf16_dep],
)
test('cnor_fs_utf16_tests', cnor_fs_utf16_tests_exe)
