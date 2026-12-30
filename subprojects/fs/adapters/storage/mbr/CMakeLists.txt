cnor_part(cnor_mbr mbr.c)
target_include_directories(cnor_mbr PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_mbr PUBLIC cnor_block)
target_link_libraries(cnor_mbr PRIVATE cnor_binary cnor_math)
