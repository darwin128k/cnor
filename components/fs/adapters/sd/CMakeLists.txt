cnor_part(cnor_fs_sd_card card.c)
target_link_libraries(cnor_fs_sd_card PUBLIC cnor_fs_block)
target_link_libraries(cnor_fs_sd_card PUBLIC lh_core)
