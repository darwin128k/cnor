cnor_part(cnor_elf32 elf32.c)
target_link_libraries(cnor_elf32 PUBLIC lh_base)
target_link_libraries(cnor_elf32 PRIVATE lh_binary lh_math lh_math_pow2 lh_math_align lh_memory_view)
