# The model's stopped snapshot independently counts physical transitions,
# selected interrupt deliveries and column reads. The guest cannot set these.
string(REPLACE "\\\"" "\"" snapshot "${observer}")
foreach(pair "keypad_irqs:8" "transitions:8" "column_reads:54")
    string(REPLACE ":" ";" fields "${pair}")
    list(GET fields 0 field)
    list(GET fields 1 expected)
    if(NOT snapshot MATCHES "\"${field}\"[ \t]*:[ \t]*${expected}[ \t]*[,}]")
        message(FATAL_ERROR "DB2010 keypad observation missing exact ${field}=${expected}")
    endif()
endforeach()
message(STATUS "CNOR DB2010 model: 8 contact changes, 8 IRQs, 54 column reads")
