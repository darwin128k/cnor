cmake_minimum_required(VERSION 3.10)
# QMP commands are emitted via CMake itself, with no shell or Python dependency.
execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "{\"execute\":\"qmp_capabilities\"}")
execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "{\"execute\":\"cont\"}")
foreach(attempt RANGE 1 10)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E sleep 1)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E echo
        "{\"execute\":\"qom-get\",\"arguments\":{\"path\":\"/machine\",\"property\":\"display\"}}")
endforeach()
execute_process(COMMAND "${CMAKE_COMMAND}" -E echo "{\"execute\":\"quit\"}")
