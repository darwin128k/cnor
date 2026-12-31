cnor_part(cnor_fs_mbr mbr.c)
target_link_libraries(cnor_fs_mbr PUBLIC cnor_fs_block)
target_link_libraries(cnor_fs_mbr PUBLIC lh_core)
