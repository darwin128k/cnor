cnor_part(cnor_fs_ext2 ext2.c reader.c superblock.c group.c inode.c directory.c)
target_link_libraries(cnor_fs_ext2 PUBLIC cnor_fs_block_bytes cnor_fs_path cnor_fs_metadata
    cnor_fs_clock_seconds)
target_link_libraries(cnor_fs_ext2 PUBLIC lh_core)
