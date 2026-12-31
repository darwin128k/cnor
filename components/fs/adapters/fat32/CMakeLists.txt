cnor_part(cnor_fs_fat32 fat32.c)
target_link_libraries(cnor_fs_fat32 PUBLIC cnor_fs_fat)
target_link_libraries(cnor_fs_fat32 PUBLIC lh_bool lh_size lh_numeric_fixed)
