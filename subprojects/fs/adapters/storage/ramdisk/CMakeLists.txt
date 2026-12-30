cnor_part(cnor_ramdisk ramdisk.c)
target_include_directories(cnor_ramdisk PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_ramdisk PUBLIC cnor_block)
target_link_libraries(cnor_ramdisk PRIVATE cnor_memory_bytes)
