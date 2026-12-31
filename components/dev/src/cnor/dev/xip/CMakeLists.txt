cnor_part(cnor_dev_xip xip.c)
target_link_libraries(cnor_dev_xip PUBLIC lh_bool lh_size lh_addr)
target_link_libraries(cnor_dev_xip PRIVATE lh_math_pow2 lh_math_align)
