cnor_part(cnor_service service.c)
target_link_libraries(cnor_service PUBLIC lh_text)
target_link_libraries(cnor_service PUBLIC lh_bool lh_null lh_size lh_numeric_fixed)
