cnor_part(cnor_fs_ramdisk ramdisk.c)
target_link_libraries(cnor_fs_ramdisk PUBLIC cnor_fs_block)
target_link_libraries(cnor_fs_ramdisk PUBLIC lh)
