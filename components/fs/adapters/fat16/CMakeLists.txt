cnor_part(cnor_fs_fat16 fat16.c)
target_link_libraries(cnor_fs_fat16 PUBLIC cnor_fs_fat)
target_link_libraries(cnor_fs_fat16 PUBLIC lh_bool lh_size lh_numeric_fixed)
