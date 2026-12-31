cnor_part(cnor_fs_ext2 ext2.c reader.c superblock.c group.c inode.c directory.c)
target_link_libraries(cnor_fs_ext2 PUBLIC cnor_fs_block_bytes cnor_fs_path)
target_link_libraries(cnor_fs_ext2 PRIVATE cnor_math_range)
target_link_libraries(cnor_fs_ext2 PUBLIC lh)
