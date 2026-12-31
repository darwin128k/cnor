cnor_part(cnor_db2010_handoff handoff.c)
target_link_libraries(cnor_db2010_handoff PUBLIC cnor_types)
target_include_directories(cnor_db2010_handoff PUBLIC "${PROJECT_SOURCE_DIR}")
target_link_libraries(cnor_db2010_handoff PUBLIC cnor_boot)
