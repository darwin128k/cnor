# The stopped snapshot reports the host-backed card counters independently of the guest.
string(REPLACE "\\\"" "\"" snapshot "${observer}")
# Restrict matching to the small named object; LCD snapshots may contain many MiB.
string(FIND "${snapshot}" "\"memorystick_slot\"" start REVERSE)
if(start LESS 0)
    message(FATAL_ERROR "No Memory Stick object in QMP snapshot")
endif()
string(SUBSTRING "${snapshot}" ${start} 1024 region)
string(REGEX MATCH "\"memorystick_slot\"[ \t]*:[ \t]*\\{[^}]*\\}" card "${region}")
if(NOT card OR NOT card MATCHES "\"card_present\"[ \t]*:[ \t]*true" OR
   NOT card MATCHES "\"profile\"[ \t]*:[ \t]*\"pro-card\"" OR
   NOT card MATCHES "\"powered\"[ \t]*:[ \t]*false" OR
   NOT card MATCHES "\"sectors\"[ \t]*:[ \t]*133120([,}])" OR
   NOT card MATCHES "\"sectors_written\"[ \t]*:[ \t]*0([,}])")
    message(FATAL_ERROR "Unexpected Memory Stick state in independent snapshot: ${card}")
endif()
string(REGEX MATCH "\"sectors_read\"[ \t]*:[ \t]*([0-9]+)" reads "${card}")
set(read_count "${CMAKE_MATCH_1}")
string(REGEX MATCH "\"commands\"[ \t]*:[ \t]*([0-9]+)" commands "${card}")
set(command_count "${CMAKE_MATCH_1}")
if(NOT reads OR NOT commands OR read_count LESS 1 OR command_count LESS 1)
    message(FATAL_ERROR "No actual card data reads recorded by the model")
endif()
file(SHA256 "${CNOR_CARD}" card_after)
if(NOT card_after STREQUAL card_before)
    message(FATAL_ERROR "Read-only Memory Stick image changed")
endif()
message(STATUS "CNOR DB2010 Memory Stick: ${read_count} sectors read, ${command_count} commands, 0 writes; image unchanged")
