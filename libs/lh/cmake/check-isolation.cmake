cmake_minimum_required(VERSION 3.10)

if(NOT LH_CHECK_DIR)
    message(FATAL_ERROR "Supply LH_CHECK_DIR for the disposable consumer build")
endif()
get_filename_component(lh_root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
get_filename_component(check_dir "${LH_CHECK_DIR}" ABSOLUTE)
set(source "${check_dir}/source")
set(build "${check_dir}/build")
file(MAKE_DIRECTORY "${source}" "${build}")

# Test the actual usage requirements, not a manually constructed -I list.
file(WRITE "${source}/CMakeLists.txt" [=[
cmake_minimum_required(VERSION 3.10)
project(lh_isolation LANGUAGES C)
set(LH_BUILD_TESTS OFF)
add_subdirectory("${LH_ROOT}" lh EXCLUDE_FROM_ALL)
add_executable(positive positive.c)
target_link_libraries(positive PRIVATE lh_math)
add_executable(unrelated_header EXCLUDE_FROM_ALL negative.c)
target_link_libraries(unrelated_header PRIVATE lh_math)
add_executable(private_header EXCLUDE_FROM_ALL private.c)
target_link_libraries(private_header PRIVATE lh_memory_view)
add_executable(compiler_only compiler.c)
target_link_libraries(compiler_only PRIVATE lh_compiler)
add_executable(compiler_base_header EXCLUDE_FROM_ALL compiler_base.c)
target_link_libraries(compiler_base_header PRIVATE lh_compiler)
]=])
file(WRITE "${source}/positive.c"
    "#include \"lh/math.h\"\n#include \"lh/size/types.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/negative.c"
    "#include \"lh/math.h\"\n#include \"lh/elf32.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/private.c"
    "#include \"lh/memory/view.h\"\n#include \"lh/math.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/compiler.c"
    "#include \"lh/compiler/type.h\"\n#include \"lh/compiler/attribute/unused.h\"\nint main(void) { LH_COMPILER_ATTRIBUTE_UNUSED(LH_COMPILER_TYPE); return 0; }\n")
file(WRITE "${source}/compiler_base.c"
    "#include \"lh/compiler/type.h\"\n#include \"lh/bool.h\"\nint main(void) { return 0; }\n")

execute_process(COMMAND "${CMAKE_COMMAND}" "-DLH_ROOT=${lh_root}" "${source}"
    WORKING_DIRECTORY "${build}" RESULT_VARIABLE configured)
if(NOT configured STREQUAL "0")
    message(FATAL_ERROR "Could not configure the isolation probe")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target positive
    RESULT_VARIABLE positive)
if(NOT positive STREQUAL "0")
    message(FATAL_ERROR "The declared math and primitive headers must be visible")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target compiler_only
    RESULT_VARIABLE compiler_only)
if(NOT compiler_only STREQUAL "0")
    message(FATAL_ERROR "The compiler must build without a base dependency")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target compiler_base_header
    RESULT_VARIABLE compiler_base OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(compiler_base STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/bool[.]h")
    message(FATAL_ERROR "The compiler component leaked base headers")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target unrelated_header
    RESULT_VARIABLE negative OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(negative STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/elf32[.]h")
    message(FATAL_ERROR "An unrelated ELF32 header was visible or the negative probe did not fail as expected")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target private_header
    RESULT_VARIABLE negative OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(negative STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/math[.]h")
    message(FATAL_ERROR "The private math dependency leaked into the view consumer")
endif()
message(STATUS "LH isolation verified: unrelated and private headers are not exposed")
