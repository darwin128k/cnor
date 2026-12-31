lh_part(lh_elf32 elf32.c)
target_link_libraries(lh_elf32 PRIVATE lh_binary lh_math lh_memory_view)
target_link_libraries(lh_elf32 PUBLIC lh_types)
