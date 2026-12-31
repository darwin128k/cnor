cnor_part(cnor_db2010_mstick mstick.c)
target_link_libraries(cnor_db2010_mstick PUBLIC lh_bool lh_size lh_numeric_fixed lh_addr)
target_include_directories(cnor_db2010_mstick PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_db2010_mstick PUBLIC cnor_fs_mstick_pro cnor_dev)
