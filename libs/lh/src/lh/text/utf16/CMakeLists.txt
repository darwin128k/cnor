lh_part(lh_text_utf16 utf16.c)
target_link_libraries(lh_text_utf16 PUBLIC lh_types)
target_link_libraries(lh_text_utf16 PRIVATE lh_text_utf8)
