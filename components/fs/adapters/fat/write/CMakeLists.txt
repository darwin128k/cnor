cnor_part(cnor_fs_fat_write write.c)
target_link_libraries(cnor_fs_fat_write PUBLIC cnor_fs_fat)
target_link_libraries(cnor_fs_fat_write PUBLIC lh)
