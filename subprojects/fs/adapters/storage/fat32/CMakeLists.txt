cnor_part(cnor_fat32 fat32.c)
target_include_directories(cnor_fat32 PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_fat32 PUBLIC cnor_fat)
target_link_libraries(cnor_fat32 PUBLIC cnor_types)
