cnor_part(cnor_fat_write write.c)
target_link_libraries(cnor_fat_write PUBLIC cnor_fat PRIVATE cnor_math)
target_link_libraries(cnor_fat_write PUBLIC cnor_types)
