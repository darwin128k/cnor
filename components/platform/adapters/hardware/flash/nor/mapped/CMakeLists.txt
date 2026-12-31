cnor_part(cnor_flash_nor_mapped mapped.c)
target_include_directories(cnor_flash_nor_mapped PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_flash_nor_mapped PUBLIC cnor_dev_flash_nor lh_bool lh_size lh_numeric_fixed lh_addr)
