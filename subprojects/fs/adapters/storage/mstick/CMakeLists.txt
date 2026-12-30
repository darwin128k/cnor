cnor_part(cnor_mstick_pro pro.c attributes.c)
target_include_directories(cnor_mstick_pro PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_mstick_pro PUBLIC cnor_block)
target_link_libraries(cnor_mstick_pro PRIVATE cnor_binary)
