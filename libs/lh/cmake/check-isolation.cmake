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
target_link_libraries(positive PRIVATE lh_math_range)
add_executable(unrelated_header EXCLUDE_FROM_ALL negative.c)
target_link_libraries(unrelated_header PRIVATE lh_math_range)
add_executable(private_header EXCLUDE_FROM_ALL private.c)
target_link_libraries(private_header PRIVATE lh_memory_view)
add_executable(compiler_only compiler.c)
target_link_libraries(compiler_only PRIVATE lh_compiler)
add_executable(compiler_base_header EXCLUDE_FROM_ALL compiler_base.c)
target_link_libraries(compiler_base_header PRIVATE lh_compiler)
add_executable(base_type_only base_type.c)
target_link_libraries(base_type_only PRIVATE lh_base_type)
add_executable(base_type_base_header EXCLUDE_FROM_ALL base_type_base.c)
target_link_libraries(base_type_base_header PRIVATE lh_base_type)
add_executable(base_type_math_header EXCLUDE_FROM_ALL base_type_math.c)
target_link_libraries(base_type_math_header PRIVATE lh_base_type)
add_executable(math_bit_only math_bit.c)
target_link_libraries(math_bit_only PRIVATE lh_math_bit)
add_executable(math_bit_base_header EXCLUDE_FROM_ALL math_bit_base.c)
target_link_libraries(math_bit_base_header PRIVATE lh_math_bit)
add_executable(math_bit_extended_header EXCLUDE_FROM_ALL math_bit_extended.c)
target_link_libraries(math_bit_extended_header PRIVATE lh_math_bit)
add_executable(bit_ops_only bit_ops.c)
target_link_libraries(bit_ops_only PRIVATE lh_bit_ops)
add_executable(bit_ops_private_header EXCLUDE_FROM_ALL bit_ops_private.c)
target_link_libraries(bit_ops_private_header PRIVATE lh_bit_ops)
add_executable(pow2_only pow2.c)
target_link_libraries(pow2_only PRIVATE lh_math_pow2)
add_executable(pow2_private_header EXCLUDE_FROM_ALL pow2_private.c)
target_link_libraries(pow2_private_header PRIVATE lh_math_pow2)
add_executable(align_pow2_private_header EXCLUDE_FROM_ALL align_pow2_private.c)
target_link_libraries(align_pow2_private_header PRIVATE lh_math_align)
add_executable(align_only align.c)
target_link_libraries(align_only PRIVATE lh_math_align)
add_executable(range_multiply_header EXCLUDE_FROM_ALL range_multiply.c)
target_link_libraries(range_multiply_header PRIVATE lh_math_range)
add_executable(size_only size.c)
target_link_libraries(size_only PRIVATE lh_size)
add_executable(size_bool_header EXCLUDE_FROM_ALL size_bool.c)
target_link_libraries(size_bool_header PRIVATE lh_size)
]=])
file(WRITE "${source}/positive.c"
    "#include \"lh/math/range.h\"\n#include \"lh/size/types.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/negative.c"
    "#include \"lh/math/range.h\"\n#include \"lh/pixel.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/private.c"
    "#include \"lh/memory/view.h\"\n#include \"lh/math/range.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/compiler.c"
    "#include \"lh/compiler/type.h\"\n#include \"lh/compiler/attribute/unused.h\"\nint main(void) { LH_COMPILER_ATTRIBUTE_UNUSED(LH_COMPILER_TYPE); return 0; }\n")
file(WRITE "${source}/compiler_base.c"
    "#include \"lh/compiler/type.h\"\n#include \"lh/bool.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/base_type.c"
    "#include \"lh/base/type.h\"\nint main(void) { return LH_BASE_TYPE_IS_SIGNED(int) ? 0 : 1; }\n")
file(WRITE "${source}/base_type_base.c"
    "#include \"lh/base/type.h\"\n#include \"lh/bool.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/base_type_math.c"
    "#include \"lh/base/type.h\"\n#include \"lh/math/range.h\"\nint main(void) { return 0; }\n")

file(WRITE "${source}/math_bit.c"
    "#include \"lh/math/bit.h\"\nint main(void) { return LH_MATH_BIT_AND(3u, 1u) == 1u ? 0 : 1; }\n")
file(WRITE "${source}/math_bit_base.c"
    "#include \"lh/math/bit.h\"\n#include \"lh/bool.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/math_bit_extended.c"
    "#include \"lh/math/bit.h\"\n#include \"lh/bit/ops.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/bit_ops.c"
    "#include \"lh/bit/ops.h\"\nint main(void) { return lh_bit_ops_mask_u32(31u) == 0x80000000u ? 0 : 1; }\n")
file(WRITE "${source}/bit_ops_private.c"
    "#include \"lh/bit/ops.h\"\n#include \"lh/math/bit.h\"\nint main(void) { return 0; }\n")

file(WRITE "${source}/pow2.c"
    "#include \"lh/math/pow2.h\"\nint main(void) { return lh_math_pow2_is_u64(8u) ? 0 : 1; }\n")
file(WRITE "${source}/pow2_private.c"
    "#include \"lh/math/pow2.h\"\n#include \"lh/math/bit.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/align_pow2_private.c"
    "#include \"lh/math/align.h\"\n#include \"lh/math/pow2.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/align.c"
    "#include \"lh/math/align.h\"\nint main(void) { return lh_math_align_is_u64(8u, 4u) ? 0 : 1; }\n")
file(WRITE "${source}/size.c"
    "#include \"lh/size/types.h\"\nint main(void) { return sizeof(lh_size_t) == sizeof(sizeof(0)) ? 0 : 1; }\n")
file(WRITE "${source}/size_bool.c"
    "#include \"lh/size/types.h\"\n#include \"lh/bool.h\"\nint main(void) { return 0; }\n")
file(WRITE "${source}/range_multiply.c"
    "#include \"lh/math/range.h\"\n#include \"lh/math/multiply.h\"\nint main(void) { return 0; }\n")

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
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target base_type_only
    RESULT_VARIABLE base_type_only)
if(NOT base_type_only STREQUAL "0")
    message(FATAL_ERROR "The base type component must build independently")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target base_type_base_header
    RESULT_VARIABLE base_type_base OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(base_type_base STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/bool[.]h")
    message(FATAL_ERROR "The base type component leaked base headers")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target base_type_math_header
    RESULT_VARIABLE base_type_math OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(base_type_math STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/math/range[.]h")
    message(FATAL_ERROR "The base type component leaked math headers")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target unrelated_header
    RESULT_VARIABLE negative OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(negative STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/pixel[.]h")
    message(FATAL_ERROR "An unrelated pixel header was visible or the negative probe did not fail as expected")
endif()
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target private_header
    RESULT_VARIABLE negative OUTPUT_VARIABLE log ERROR_VARIABLE errors)
if(negative STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "lh/math/range[.]h")
    message(FATAL_ERROR "The private math dependency leaked into the view consumer")
endif()
foreach(probe math_bit_only bit_ops_only pow2_only align_only size_only)
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target ${probe}
        RESULT_VARIABLE positive)
    if(NOT positive STREQUAL "0")
        message(FATAL_ERROR "Independent contract failed: ${probe}")
    endif()
endforeach()
foreach(probe math_bit_base_header math_bit_extended_header bit_ops_private_header
        pow2_private_header align_pow2_private_header range_multiply_header size_bool_header)
    if(probe STREQUAL "math_bit_base_header" OR probe STREQUAL "size_bool_header")
        set(header "lh/bool[.]h")
    elseif(probe STREQUAL "math_bit_extended_header")
        set(header "lh/bit/ops[.]h")
    elseif(probe STREQUAL "align_pow2_private_header")
        set(header "lh/math/pow2[.]h")
    elseif(probe STREQUAL "range_multiply_header")
        set(header "lh/math/multiply[.]h")
    else()
        set(header "lh/math/bit[.]h")
    endif()
    execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" --target ${probe}
        RESULT_VARIABLE negative OUTPUT_VARIABLE log ERROR_VARIABLE errors)
    if(negative STREQUAL "0" OR NOT "${log}\n${errors}" MATCHES "${header}")
        message(FATAL_ERROR "Undeclared dependency leaked: ${probe}")
    endif()
endforeach()
message(STATUS "LH isolation verified: unrelated and private headers are not exposed")
