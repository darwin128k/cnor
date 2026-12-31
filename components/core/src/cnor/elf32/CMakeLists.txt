cnor_part(cnor_elf32 elf32.c)
target_link_libraries(cnor_elf32 PUBLIC lh)
target_link_libraries(cnor_elf32 PRIVATE cnor_math_range cnor_math_multiply)
