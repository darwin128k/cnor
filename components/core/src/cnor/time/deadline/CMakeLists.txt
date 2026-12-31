cnor_part(cnor_deadline deadline.c)
target_link_libraries(cnor_deadline PUBLIC lh_bool lh_null lh_size lh_numeric_fixed)
target_link_libraries(cnor_deadline PRIVATE lh_math_add)
