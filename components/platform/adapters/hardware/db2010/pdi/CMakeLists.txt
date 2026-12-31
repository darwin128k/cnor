cnor_part(cnor_db2010_pdi_packet packet.c)
target_link_libraries(cnor_db2010_pdi_packet PUBLIC lh_bool lh_size lh_numeric_fixed)
target_include_directories(cnor_db2010_pdi_packet PUBLIC "${PROJECT_SOURCE_DIR}")
