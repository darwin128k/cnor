cnor_part(cnor_db2010_handoff handoff.c)
target_link_libraries(cnor_db2010_handoff PUBLIC lh_bool lh_null lh_config lh_size lh_numeric_fixed lh_addr)
target_include_directories(cnor_db2010_handoff PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_db2010_handoff PUBLIC cnor_boot)
