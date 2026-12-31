lh_part(lh_compiler_freestanding_probe freestanding.c)
target_link_libraries(lh_compiler_freestanding_probe PRIVATE lh_compiler)
if(MSVC)
    target_compile_options(lh_compiler_freestanding_probe PRIVATE /X)
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lh_compiler_freestanding_probe PRIVATE -nostdinc)
endif()

add_executable(lh_compiler_tests test.c)
target_link_libraries(lh_compiler_tests PRIVATE lh_compiler)
add_test(NAME compiler.native COMMAND lh_compiler_tests)

lh_reject_definition(LH_COMPILER_BAD_BYTE lh_compiler "LH_COMPILER_BYTE_BITS" "1u" "lh/compiler/byte.h")
